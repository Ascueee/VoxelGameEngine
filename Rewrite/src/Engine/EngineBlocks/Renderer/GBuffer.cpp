#include <GBuffer.hpp>

GBuffer::GBuffer(){}

void GBuffer::Load(){

    renderPass = Shader("/Users/hayyan/Desktop/Repos/CPPEngine/Rewrite/src/Assets/Shaders/RenderPass.vert",
        "/Users/hayyan/Desktop/Repos/CPPEngine/Rewrite/src/Assets/Shaders/RenderPass.frag");
    
    glGenFramebuffers(1, &handle);
    glBindFramebuffer(GL_FRAMEBUFFER, handle);

    //generates position texture for rendering
    glGenTextures(1, &gPosition);
    glBindTexture(GL_TEXTURE_2D, gPosition);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, 1280, 720, 0, GL_RGBA, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, gPosition, 0);

    //generates color texture for rendering
    glGenTextures(1, &gDiffuse);
    glBindTexture(GL_TEXTURE_2D, gDiffuse);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, 1280, 720, 0, GL_RGBA, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, gDiffuse, 0);

    glGenTextures(1, &gNormal);
    glBindTexture(GL_TEXTURE_2D, gNormal);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, 1280, 720, 0, GL_RGBA, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT2, GL_TEXTURE_2D, gNormal, 0);

    //attaches for buffers for drawing
    unsigned int attachments[3] = { GL_COLOR_ATTACHMENT0, GL_COLOR_ATTACHMENT1, GL_COLOR_ATTACHMENT2};
    glDrawBuffers(3, attachments);

    //Generates depth buffer
    glGenRenderbuffers(1, &rboDepth);
    glBindRenderbuffer(GL_RENDERBUFFER, rboDepth);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, 1280, 720);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, rboDepth);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        std::cout << "Framebuffer not complete!" << std::endl;
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    //initialize the render quad for the render pass
    glGenBuffers(1, &quad.renderQuadVBO);
    glGenVertexArrays(1, &quad.renderQuadVAO);

    glBindVertexArray(quad.renderQuadVAO);

    glBindBuffer(GL_ARRAY_BUFFER, quad.renderQuadVBO);
    glBufferData(GL_ARRAY_BUFFER, quad.quadVertices.size() * sizeof(float), quad.quadVertices.data(), GL_STATIC_DRAW);

    //sends renderquad vertex data to gpu for rendering
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*) 0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0); 
    glBindVertexArray(0); 
}

//Binds the Gbuffer to the gpu to get ready to be used for rendering steps
void GBuffer::InitializeGBuffer(){
    glBindFramebuffer(GL_FRAMEBUFFER, handle);
    glViewport(0, 0, 1280, 720);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);
}

void GBuffer::RenderQuadToScreen(CameraController* camera, float screenWidth, float screenHeight){
    glBindVertexArray(quad.renderQuadVAO);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(0, 0, screenWidth, screenHeight);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glDisable(GL_DEPTH_TEST);

    renderPass.Use();

    //binds position
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, gPosition);
    renderPass.setInt("gPosition", 0);

    //binds diffuse
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, gDiffuse);
    renderPass.setInt("gDiffuse", 1);

    //binds normal
    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_2D, gNormal);
    renderPass.setInt("gNormal", 2);

    renderPass.setVec3("viewPos", camera->position);

    DirectionalLight sun;
    sun.SetPosition(glm::normalize(glm::vec3(-0.7f, 0.7f, -0.5f)));
    sun.SetColor(glm::vec3(1.0f, 1.0f, 1.0f));
    sun.SetAmbient(glm::vec3(0.7f));
    sun.SetSpecular(glm::vec3(0.8f));

    PointLight testPointLight;
    testPointLight.SetPosition(camera->position);
    testPointLight.SetColor(glm::vec3(0.5f, 0.5f, 0.5f));
    testPointLight.SetAmbient(glm::vec3(0.01f, 0.01f, 0.01f));
    testPointLight.SetSpecular(glm::vec3(0.1f, 0.1f, 0.1f));
    testPointLight.SetConstant(1.0f);
    testPointLight.SetLinear(0.01f);
    testPointLight.SetQuadratic(0.001f);

    //set lighting shader vars
    renderPass.setVec3("dirLight.direction", sun.GetPosition());
    renderPass.setVec3("dirLight.ambient", sun.GetAmbient());
    renderPass.setVec3("dirLight.diffuse", sun.GetColor());
    renderPass.setVec3("dirLight.specular", sun.GetSpecular());

    renderPass.setVec3("pointLights[0].position", testPointLight.GetPosition());
    renderPass.setVec3("pointLights[0].diffuse", testPointLight.GetColor());
    renderPass.setVec3("pointLights[0].ambient", testPointLight.GetAmbient());
    renderPass.setVec3("pointLights[0].specular", testPointLight.GetSpecular());
    renderPass.setFloat("pointLights[0].constant", testPointLight.GetConstant());
    renderPass.setFloat("pointLights[0].linear", testPointLight.GetLinear());
    renderPass.setFloat("pointLights[0].quadratic", testPointLight.GetQuadratic());

    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);
    glEnable(GL_DEPTH_TEST);
}

//Unbinds the gbuffer so other rendering steps can take over
void GBuffer::UnBindBuffer(float screenWidth, float screenHeight){
    glBindFramebuffer(GL_READ_FRAMEBUFFER, handle);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
    glBlitFramebuffer(0, 0, 1280, 720, 0, 0, screenWidth, screenHeight, GL_DEPTH_BUFFER_BIT, GL_NEAREST);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}
