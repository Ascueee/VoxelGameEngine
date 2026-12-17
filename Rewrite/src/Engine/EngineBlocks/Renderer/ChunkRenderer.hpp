#pragma once
#include <Mesh.hpp>
#include <Shader.h>
#include <CameraController.hpp>
#include <TextureAtlasStorage.hpp>
#include <Material.hpp>
#include <GBuffer.hpp>

class ChunkRenderer{
    public:
        ChunkRenderer();
        static void Load();
        static void LoadMesh(Mesh& mesh);
        static void GeometryPass(Mesh& mesh, glm::vec3 position);
        static void SetCamera(CameraController* camera);
    private:
        static Shader geometryPass;
        static CameraController* camera;
};