#include <Rig.hpp>

Rig::Rig(){}

void Rig::SetName(std::string name){
    this->name = name;
}

void Rig::SetRootName(std::string name){
    this->rootName = name;
}

void Rig::SetInverseRootTransform(glm::mat4 inverseRootTransform){
    this->inverseRootTransform = inverseRootTransform;
}

void Rig::AddBone(Bone& bone, std::string boneName){
    bone.name = boneName;

    //The bone does not exist add it
    if(GetBone(boneName) == nullptr){
        bone.id = amountOfBones;
        skeleton.emplace(bone.name, bone);
        amountOfBones++;
    }
}

std::string Rig::GetName(){
    return name;
}

Bone* Rig::GetRoot(){
    return &skeleton[rootName];
}

glm::mat4 Rig::GetInverseRootTransform(){
    return inverseRootTransform;
}

int Rig::GetBoneCount(){
    return amountOfBones;
}

Bone* Rig::GetBone(std::string boneName){

    if(skeleton.find(boneName) == skeleton.end()){
        return nullptr;
    }
    else{
        return &skeleton[boneName];
    }

}