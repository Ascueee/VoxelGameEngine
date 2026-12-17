#include <Model.hpp>

Model::Model(){}

void Model::AddMesh(std::string name, Mesh mesh){
    ModelNode node;
    node.meshName = name;
    node.mesh = mesh;
    nodes.emplace(name, node);
}

void Model::SetName(std::string name){
    this->name = name;
}

void Model::SetRigName(std::string rigName){
    this->rigName = rigName;
}

void Model::SetIsAnimated(bool isAnimated){
    this->isAnimated = isAnimated;
}

Mesh* Model::GetMesh(std::string name){
    if(nodes.find(name) != nodes.end()){
        return &nodes.at(name).mesh;
    }
    else{
        return &nodes["Cube"].mesh;
    }
}

std::string Model::GetName(){
    return name;
}

std::string Model::GetRigName(){
    return rigName;
}

bool Model::GetIsAnimated(){
    return isAnimated;
}

std::unordered_map<std::string, ModelNode>* Model::GetNodes(){
    return &nodes;
}