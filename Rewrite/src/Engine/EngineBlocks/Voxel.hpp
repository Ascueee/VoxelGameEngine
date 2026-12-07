#pragma once
#include <iostream>
#include <vector>

enum VoxelType{
    AIRVOXEL,
    SOLIDVOXEL,
    LIQUIDVOXEL,
    FOLIAGEVOXEL
};

enum VoxelFace{
    TOPFACE,
    BOTTOMFACE,
    RIGHTFACE,
    LEFTFACE,
    FRONTFACE,
    BACKFACE
};

class Voxel{
    public:
        Voxel();
        void SetName(std::string name);
        void SetId(unsigned int id);
        void SetTextureIds(std::vector<unsigned int> textureIds);
        void SetVoxelMesh(std::string voxelMesh);
        void SetType(VoxelType type);
        void SetIsCullable(bool isCullable);
        std::string GetName();
        unsigned int GetId();
        std::string GetVoxelMesh();
        std::vector<unsigned int> GetTextureIds();
        unsigned int GetTextureId(VoxelFace currentFace);
        VoxelType GetType();
        bool GetIsCullable();
    private:
        std::string name;
        unsigned int id;
        std::string voxelMesh;
        std::vector<unsigned int> textureIds;
        VoxelType type;
        bool isCullable = true;
};