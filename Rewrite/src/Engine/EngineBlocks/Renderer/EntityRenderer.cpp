#include <EntityRenderer.hpp>

Shader EntityRenderer::geometryPass;
CameraController* EntityRenderer::camera;
EntityRenderer::EntityRenderer(){}

void EntityRenderer::Load(){
    geometryPass = Shader("/Users/hayyan/Desktop/Repos/CPPEngine/Rewrite/src/Assets/Shaders/GeometryPassEntity.vert",
        "/Users/hayyan/Desktop/Repos/CPPEngine/Rewrite/src/Assets/Shaders/GeometryPass.frag");
}


void EntityRenderer::SetCamera(CameraController* camera){
    EntityRenderer::camera = camera;
}

void EntityRenderer::LoadMesh(Mesh& mesh){
    glGenBuffers(1, &mesh.GetVBO());
    glGenVertexArrays(1, &mesh.GetVAO());
    glGenBuffers(1, &mesh.GetEBO());

    glBindVertexArray(mesh.GetVAO());

    glBindBuffer(GL_ARRAY_BUFFER, mesh.GetVBO());
    glBufferData(GL_ARRAY_BUFFER, mesh.GetVertices().size() * sizeof(float), mesh.GetVertices().data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 16 * sizeof(float), (void*) 0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 16 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 16 * sizeof(float), (void*)(5 * sizeof(float)));
    glEnableVertexAttribArray(2);

    //upload BoneIDs
    glVertexAttribPointer(3, 4, GL_FLOAT, GL_FALSE, 16 * sizeof(float), (void*)(8 * sizeof(float)));
    glEnableVertexAttribArray(3);

    //Upload Weights
    glVertexAttribPointer(4, 4, GL_FLOAT, GL_FALSE, 16 * sizeof(float), (void*)(12 * sizeof(float)));
    glEnableVertexAttribArray(4);
    
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.GetEBO());
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, mesh.GetIndices().size() * sizeof(unsigned int), mesh.GetIndices().data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ARRAY_BUFFER, 0); 
    glBindVertexArray(0);
}

//Uploads geometry to the set GBuffer runs after gBuffer is initialized
void EntityRenderer::GeometryPass(Mesh& mesh, Transform* transform, Texture* texture, AnimationController* controller){
    glBindVertexArray(mesh.GetVAO());
    geometryPass.Use();

    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, transform->position);
    model = glm::rotate(model, transform->rotation.x, glm::vec3(0, 1, 0));
    model = glm::rotate(model, transform->rotation.y, glm::vec3(0, 0, 1));
    model = glm::rotate(model, transform->rotation.z, glm::vec3(1, 0, 0));
    model = glm::scale(model, transform->scale);
    
    geometryPass.setMat4("view", camera->GetView());
    geometryPass.setMat4("projection", camera->GetProjection());
    geometryPass.setMat4("model", model);

    if(controller == nullptr || controller->finalBoneMatrices.empty()){
        geometryPass.setBool("isAnimated", false);
    }
    else{
        geometryPass.setBool("isAnimated", true);
        geometryPass.setMat4Array("finalBoneMatrices", controller->finalBoneMatrices);
    }
    //set texture
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture->GetHandle());
    geometryPass.setInt("diffuse", 0);

    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    glDrawElements(GL_TRIANGLES, mesh.GetIndices().size(), GL_UNSIGNED_INT, 0);
}