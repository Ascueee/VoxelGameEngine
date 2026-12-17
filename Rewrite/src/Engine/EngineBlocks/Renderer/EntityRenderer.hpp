#pragma once
#include <Mesh.hpp>
#include <Shader.h>
#include <CameraController.hpp>
#include <TextureAtlasStorage.hpp>
#include <Transform.hpp>
#include <Material.hpp>
#include <GBuffer.hpp>
#include <AnimationController.hpp>

class EntityRenderer{
    public:
        EntityRenderer();
        static void Load();
        static void LoadMesh(Mesh& mesh);
        static void GeometryPass(Mesh& mesh, Transform* transform, Texture* texture, AnimationController* controller);
        static void SetCamera(CameraController* camera);
    private:
        static Shader geometryPass;
        static CameraController* camera;

};