#include <BlockMesh.hpp>
BlockMesh::BlockMesh(){}

void BlockMesh::AddFace(std::string name, std::vector<unsigned int> indices){
    faceIndices.emplace(name, indices);
}

std::vector<float>& BlockMesh::GetVertices(){
    return vertices;
}

std::vector<unsigned int>& BlockMesh::GetFaceIndices(std::string face){
    return faceIndices.at(face);
}

std::vector<unsigned int>& BlockMesh::GetFaceIndices(VoxelFace face){
    if(face == VoxelFace::TOPFACE)
        return faceIndices.at("Top");
    else if(face == VoxelFace::BOTTOMFACE)
        return faceIndices.at("Bottom");
    else if(face == VoxelFace::RIGHTFACE)
        return faceIndices.at("Right");
    else if(face == VoxelFace::LEFTFACE)
        return faceIndices.at("Left");
    else if(face == VoxelFace::FRONTFACE)
        return faceIndices.at("Front");
    else if(face == VoxelFace::BACKFACE)
        return faceIndices.at("Back");
    else{
        return faceIndices.at("Top");
    }
}

std::unordered_map<std::string, std::vector<unsigned int>>& BlockMesh::GetFaceMap(){
    return faceIndices;
}