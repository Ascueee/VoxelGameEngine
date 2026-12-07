#pragma once
#include <iostream>
#include <VoxelGrid.hpp>
#include <fastnoise/FastNoise.h>
#include <VoxelStorage.hpp>
#include <TreeBuilder.hpp>
#include <BiomeStorage.hpp>
#include <Biome.hpp>

enum Stage{
    TERRAINSHAPE,
    DECORATION,
    WATER,
};


struct Chunk;

class TerrainBuilder{
    public:
        TerrainBuilder();
        static void Load();
        static Chunk GenerateTerrain(Chunk& chunk);
        static void TerrainShape(Chunk& chunk);
        static void TerrainDecorations(Chunk& chunk);
        static void TerrainWaterLevel(Chunk& chunk);
    private:
        static int baseTerrainHeight;
        static int baseWaterHeight;
        static thread_local BiomeType currentBiomeType;
        static FastNoise tempreture;
        static FastNoise vegitation;
        static FastNoise decoration;
        static FastNoise treePlacement;
        static FastNoise mountainess;
        static FastNoise islandness;
        static FastNoise errosion;
};