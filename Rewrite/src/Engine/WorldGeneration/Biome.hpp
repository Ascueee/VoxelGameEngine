#pragma once
#include <iostream>
#include <unordered_map>
#include <glm/glm.hpp>
#include <string> 

enum BiomeType{
    Ocean,
    Coast,
    Island
};

class Biome{
    public:
        Biome();
        void SetName(std::string name);
        void SetType(BiomeType type);
        void SetTempreture(float tempreture);
        void SetVegitation(float wetness);
        void SetBlockPallet(std::vector<int> blockPallet);
        void SetDecorationPallet(std::unordered_map<std::string, int> decorationPallet);
        std::string GetName();
        BiomeType GetType();
        float GetTempreture();
        float GetVegitation();
        std::vector<int> GetBlockPallet();
        unsigned int GetDecorationBlock(float foliageNoise);
    private:
        std::string name;
        BiomeType type;
        float tempreture;
        float vegitation;
        std::vector<int> blockPallet;
        std::unordered_map<std::string, int> decorationPallet;
};