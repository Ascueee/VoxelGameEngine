#version 330 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec2 aUV;
layout(location = 2) in vec3 aNormal;
layout(location = 3) in vec4 boneIds;
layout(location = 4) in vec4 weights;

uniform mat4 view;
uniform mat4 projection;
uniform mat4 model;

const int MAX_BONES = 100;
const int MAX_BONE_INFLUENCE = 4;
uniform bool isAnimated;
uniform mat4 finalBoneMatrices[MAX_BONES];

out vec2 uv;
out vec3 FragPos;
out vec3 normal;

void main()
{
    vec4 localPos = vec4(aPos, 1.0);
    vec3 localNormal = aNormal;

    if (isAnimated)
    {
        mat4 skin = mat4(0.0);
        for (int i = 0; i < 4; i++)
        {
            if (boneIds[i] < 0){
                continue;
            } 
            skin += finalBoneMatrices[int(boneIds[i])] * weights[i];
        }
        if (weights.x + weights.y + weights.z + weights.w <= 0.0)
            skin = mat4(1.0);

        localPos = skin * vec4(aPos, 1.0);
        localNormal = mat3(skin) * aNormal;
    }

    vec4 worldPos = model * localPos;

    FragPos = worldPos.xyz;
    uv = aUV;

    mat3 normalMatrix = transpose(inverse(mat3(model)));
    normal = normalMatrix * localNormal;

    gl_Position = projection * view * worldPos;
}