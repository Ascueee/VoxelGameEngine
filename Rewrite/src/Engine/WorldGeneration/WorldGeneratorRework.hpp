#pragma once
#include <iostream>
#include <thread>
#include <functional>
#include <unordered_map>
#include <vector>
#include <Vector3Hash.hpp>
#include <glm/glm.hpp>
#include <VoxelGrid.hpp>
#include <TerrainBuilder.hpp>
#include <DebugRenderer.hpp>
#include <ChunkRenderer.hpp>
#include <AABB.hpp>

struct Chunk{
    VoxelGrid grid;
    std::vector<AABB> aabbsInChunk;
    AABB chunkCollider;
};

class WorldGeneratorRework{
    public:
        WorldGeneratorRework();
        static void GenerateWorld(glm::vec3 anchorPos);
        static void GenerateChunk(glm::vec3 chunkWorldPos, Chunk& chunk);
        static void GenerateMesh(Chunk& chunk);
        static void JoinThreads();
        static void GeometryPass();
        static void ForwardPass();
        static VoxelGrid* GetChunk(glm::vec3 chunkWorldPos);
    private:

        static glm::vec3 WorldPosToTerrainPos(glm::vec3 worldPos);
        static std::unordered_map<glm::vec3, Chunk, Vec3Hash> chunkCache;
        static std::vector<std::thread> worldThreads;
        static int renderDistence;
        static int chunkWidth;
        static int chunkHeight;
        static int voxelSize;
};