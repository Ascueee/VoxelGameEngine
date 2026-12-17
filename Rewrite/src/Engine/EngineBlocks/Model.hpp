#pragma once
#include <Mesh.hpp>
#include <unordered_map>

struct ModelNode{
    std::string meshName;
    Mesh mesh;
};

class Model{
    public:
        Model();
        void AddMesh(std::string name, Mesh mesh);
        void SetName(std::string name);
        void SetRigName(std::string rigName);
        void SetIsAnimated(bool isAnimated);
        Mesh* GetMesh(std::string name);
        std::unordered_map<std::string, ModelNode>* GetNodes();
        std::string GetName();
        std::string GetRigName();
        bool GetIsAnimated();
    private:
        std::string name;
        std::string rigName;
        bool isAnimated = false;
        std::unordered_map<std::string, ModelNode> nodes;

};