#pragma once
#include <iostream>
#include <glm/glm.hpp>
#include <glad/glad.h>
#include <Mesh.hpp>
#include <Shader.h>
#include <CameraController.hpp>
#include <PointLight.hpp>
#include <DirectionalLight.hpp>

struct RenderQuad{
    std::vector<float> quadVertices = {
        -1.0f,  1.0f, 0.0f, 0.0f, 1.0f,   
        -1.0f, -1.0f, 0.0f, 0.0f, 0.0f,   
        1.0f,  1.0f, 0.0f, 1.0f, 1.0f,   

        -1.0f, -1.0f, 0.0f, 0.0f, 0.0f,   
        1.0f, -1.0f, 0.0f, 1.0f, 0.0f,   
        1.0f,  1.0f, 0.0f, 1.0f, 1.0f    
    };
    unsigned int renderQuadVAO;
    unsigned int renderQuadVBO;
};

class GBuffer{
    public:
        GBuffer();
        void Load();
        void InitializeGBuffer();
        void UnBindBuffer(float screenWidth, float screenHeight);
        void RenderQuadToScreen(CameraController* camera, float screenWidth, float screenHeight);

    private:
        Shader renderPass;
        RenderQuad quad;
        unsigned int handle;
        unsigned int gPosition;
        unsigned int gDiffuse; 
        unsigned int gNormal;
        unsigned int rboDepth;

};