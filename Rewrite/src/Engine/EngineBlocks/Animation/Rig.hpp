#pragma once
#include <iostream>
#include <unordered_map>
#include <glm/gtc/matrix_transform.hpp>
#include <Bone.hpp>

//this class is used to store the bone data and heirarchy
//Also stores weights for the vertex to be used by the model loader to add to mesh for animations
//controls how the mesh is controled by each bone and builds the heirarchy of the bones
class Rig{
    public:
        Rig();
        void SetName(std::string name);
        void SetRootName(std::string name);
        void SetInverseRootTransform(glm::mat4 inverseRootTransform);
        void AddBone(Bone& bone, std::string boneName);
        std::string GetName();
        Bone* GetBone(std::string boneName);
        Bone* GetRoot();
        glm::mat4 GetInverseRootTransform();
        int GetBoneCount();
    private:
        std::string name;
        std::string rootName;
        int amountOfBones;
        glm::mat4 inverseRootTransform;
        std::unordered_map<std::string, Bone> skeleton;
};