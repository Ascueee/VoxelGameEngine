#pragma once
#include <iostream>
#include <unordered_map>
#include <Animation.hpp>
#include <filesystem>
#include <fstream>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

class AnimationStorage{
    public:
        AnimationStorage();
        static void Load();
        static Animation* GetAnimation(std::string animation);
    private:
        static void ProcessAnimations(const aiScene* scene, std::string animationName);
        static std::unordered_map<std::string, Animation> animations;
};