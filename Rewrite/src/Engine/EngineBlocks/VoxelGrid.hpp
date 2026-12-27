#pragma once
#include <iostream>
#include <vector>
#include <glm/glm.hpp>
#include <Mesh.hpp>
#include <BlockMesh.hpp>
#include <BlockModelStorage.hpp>
#include <VoxelStorage.hpp>
#include <TextureAtlasStorage.hpp>
#include <VoxelStorage.hpp>
#include <cstdint>

enum ChunkMesh{
    TERRAINMESH,
    FOLIAGEMESH,
    LIQUIDMESH  
};

class VoxelGrid{
    public:
        VoxelGrid();
        void SetWorldPosition(glm::vec3 worldPosition);
        void SetDimensions(unsigned int width, unsigned int height, unsigned int depth);
        void SetNeedUpdate(bool needUpdate);
        void SetIsGenerated(bool isGenerated);
        void GenerateMesh();
        void BuildMesh(BlockMesh* mesh, unsigned int currentBlock, glm::vec3 blockPos, VoxelFace currentFace);
        Mesh* GetTerrainMesh();
        glm::vec3 GetWorldPosition();
        std::vector<std::uint32_t>& GetVoxels();
        unsigned int GetWidth();
        unsigned int GetHeight();
        unsigned int GetDepth();
        bool GetNeedUpdate();
        bool GetIsGenerated();

    protected:
        unsigned int width;
        unsigned int height;
        unsigned int depth;
        Mesh terrainMesh;
        std::vector<std::uint32_t> voxels;
        glm::vec3 worldPosition;
        bool needUpdate = false; // checks if there has been an update to the grid
};