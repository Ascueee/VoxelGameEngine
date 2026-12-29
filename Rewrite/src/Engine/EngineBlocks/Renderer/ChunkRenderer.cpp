#include <ChunkRenderer.hpp>

Shader ChunkRenderer::geometryPass;
CameraController* ChunkRenderer::camera;
ChunkRenderer::ChunkRenderer(){}

void ChunkRenderer::Load(){
    geometryPass = Shader("/Users/hayyan/Desktop/Repos/CPPEngine/Rewrite/src/Assets/Shaders/GeometryPass.vert",
        "/Users/hayyan/Desktop/Repos/CPPEngine/Rewrite/src/Assets/Shaders/GeometryPass.frag");
}

void ChunkRenderer::SetCamera(CameraController* camera){
    ChunkRenderer::camera = camera;
}

void ChunkRenderer::LoadMesh(Mesh& mesh){
    glGenBuffers(1, &mesh.GetVBO());
    glGenVertexArrays(1, &mesh.GetVAO());
    glGenBuffers(1, &mesh.GetEBO());

    glBindVertexArray(mesh.GetVAO());

    glBindBuffer(GL_ARRAY_BUFFER, mesh.GetVBO());
    glBufferData(GL_ARRAY_BUFFER, mesh.GetVertices().size() * sizeof(float), mesh.GetVertices().data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*) 0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(5 * sizeof(float)));
    glEnableVertexAttribArray(2);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.GetEBO());
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, mesh.GetIndices().size() * sizeof(unsigned int), mesh.GetIndices().data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ARRAY_BUFFER, 0); 
    glBindVertexArray(0);
}

//Uploads geometry to the set GBuffer runs after gBuffer is initialized
void ChunkRenderer::GeometryPass(Mesh& mesh, glm::vec3 position){
    //Geometry pass
    glBindVertexArray(mesh.GetVAO());
    geometryPass.Use();

    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, position);
    model = glm::scale(model, glm::vec3(1));

    //set texture
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, TextureAtlasStorage::GetTexture("VanillaAtlas")->GetHandle());
    geometryPass.setInt("diffuse", 0);

    geometryPass.setMat4("view", camera->GetView());
    geometryPass.setMat4("projection", camera->GetProjection());
    geometryPass.setMat4("model", model);

    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    glDrawElements(GL_TRIANGLES, mesh.GetIndices().size(), GL_UNSIGNED_INT, 0);
}
