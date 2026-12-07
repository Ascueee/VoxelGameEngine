#pragma once
#include <iostream>
#include <unordered_map>
#include <fstream>
#include <filesystem>
#include <Biome.hpp>
#include <nlohmann/json.hpp>

NLOHMANN_JSON_SERIALIZE_ENUM(BiomeType, {
    {BiomeType::Ocean, "Ocean"},
    {BiomeType::Coast, "Coast"},
    {BiomeType::Island, "Island"}
});

class BiomeStorage{
    public:
        BiomeStorage();
        static void Load();
        //Gets a biome based on its biome type and the tempreture generated
        static Biome* GetBiome(BiomeType type, glm::vec2 climate);
    private:
        //Stores a list of bomes based on biome type
        static std::unordered_map<BiomeType, std::vector<Biome>> biomes;
};
