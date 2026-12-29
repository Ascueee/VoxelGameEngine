#pragma once
#include <iostream>
#include <thread>
#include <chrono>
#include <mutex>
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
#include <cmath>

class Chunk{
    public:
        VoxelGrid grid;
        std::vector<AABB> aabbsInChunk;
        AABB chunkCollider;
        bool isGenerated = false;
        bool isMeshGenerated = false;
        bool canRender = false;
};

class WorldGeneratorThread{
    public:
        WorldGeneratorThread();
        static void Load();
        static void SetAnchorPos(glm::vec3 anchorPos);
        static void GenerateWorld();
        static void GenerateChunkTerrain(Chunk& chunk);
        static void GenerateChunkDecorationAndMesh(Chunk& chunk);
        static void LoadChunkMeshes();
        static void GeometryPass();
        static void StartGeneratorThread();
        static void RunGeneratorThread();
        static void JoinGeneratorThread();
        static void JoinThreads();
        static glm::vec3 GameWorldPosToTerrainWorld(glm::vec3 worldPos);
        static VoxelGrid* GetChunk(glm::vec3 chunkPos);

    private:
        static int chunkWidth;
        static int chunkHeight;
        static int voxelSize;
        static int renderDistence;
        static glm::vec3 anchorPos;
        static glm::vec3 previousPos;
        static std::unordered_map<glm::vec3, Chunk, Vec3Hash> chunkCache;
        static int maxThreads;
        static std::vector<glm::vec3> chunksMeshQue;
        static std::vector<std::thread> generatorWorkerThreads;
        static std::thread mainGeneratorThread;
        static std::atomic<bool> isRunningThread;
        static std::mutex chunkMutex;
        static bool inTerrainGeneration;
};