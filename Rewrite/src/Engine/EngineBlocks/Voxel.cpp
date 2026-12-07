#include <Voxel.hpp>

Voxel::Voxel(){}

void Voxel::SetName(std::string name){
    this->name = name;
}

void Voxel::SetId(unsigned int id){
    this->id = id;
}

void Voxel::SetVoxelMesh(std::string voxelMesh){
    this->voxelMesh = voxelMesh;
}

void Voxel::SetTextureIds(std::vector<unsigned int> textureIds){
    this->textureIds = textureIds;
}

void Voxel::SetType(VoxelType type){
    this->type = type;
}

void Voxel::SetIsCullable(bool isCullable){
    this->isCullable = isCullable;
}

unsigned int Voxel::GetTextureId(VoxelFace currentFace){
    return textureIds[currentFace];
}

std::string Voxel::GetName(){
    return name;
}

unsigned int Voxel::GetId(){
    return id;
}

std::string Voxel::GetVoxelMesh(){
    return voxelMesh;
}

std::vector<unsigned int> Voxel::GetTextureIds(){
    return textureIds;
}

VoxelType Voxel::GetType(){
    return type;
}

bool Voxel::GetIsCullable(){
    return isCullable;
}