#pragma once
#include <iostream>
#include <unordered_map>
#include <Rig.hpp>
#include <filesystem>
#include <fstream>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <glm/gtc/type_ptr.hpp>

class RigStorage{
    public:
        RigStorage();
        static void Load();
        
        static Rig* GetRig(std::string rigName);
    private:
        static void ProcessNode(aiNode* node, const aiScene* scene, std::string rigName, int depth);
        static std::unordered_map<std::string, Rig> rigs;
};