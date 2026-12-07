#include "Biome.hpp"

Biome::Biome(){}

void Biome::SetName(std::string name){
    this->name = name;
}

void Biome::SetType(BiomeType type){
    this->type = type;
}

void Biome::SetTempreture(float tempreture){
    this->tempreture = tempreture;
}

void Biome::SetVegitation(float wetness){
    this->vegitation = wetness;
}

void Biome::SetBlockPallet(std::vector<int> blockPallet){
    this->blockPallet = blockPallet;
}

void Biome::SetDecorationPallet(std::unordered_map<std::string, int> decorationPallet){
    this->decorationPallet = decorationPallet;
}
float Biome::GetTempreture(){
    return tempreture;
}

float Biome::GetVegitation(){
    return vegitation;
}

std::vector<int> Biome::GetBlockPallet(){
    return blockPallet;
}

unsigned int Biome::GetDecorationBlock(float foliageNoise){
    unsigned int closestBlock = 0;
    float closestDistance = 0.25f;

    for(const auto& entry : decorationPallet){
        float distance = std::abs(std::stof(entry.first) - foliageNoise);
        if(distance < closestDistance){
            closestDistance = distance;
            closestBlock = entry.second;
        }
    }
    return closestBlock;
}

std::string Biome::GetName(){
    return name;
}

BiomeType Biome::GetType(){
    return type;
}