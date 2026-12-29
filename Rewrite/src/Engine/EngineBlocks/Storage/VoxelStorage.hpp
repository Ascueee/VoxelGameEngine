#pragma once
#include <iostream>
#include <unordered_map>
#include <fstream>
#include <filesystem>
#include <glad/glad.h>
#include <nlohmann/json.hpp>
#include <Voxel.hpp>

NLOHMANN_JSON_SERIALIZE_ENUM(VoxelType, {
    {VoxelType::AIRVOXEL, "AirVoxel"},
    {VoxelType::SOLIDVOXEL, "SolidVoxel"},
    {VoxelType::LIQUIDVOXEL, "LiquidVoxel"},
    {VoxelType::FOLIAGEVOXEL, "FoliageVoxel"}
});

class VoxelStorage{
    public:
        VoxelStorage();
        static void Load();
        static Voxel* GetVoxel(unsigned int id);
    private:
        static std::unordered_map<unsigned int, Voxel> voxels;
};