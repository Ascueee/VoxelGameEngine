#include <BiomeStorage.hpp>

std::unordered_map<BiomeType, std::vector<Biome>> BiomeStorage::biomes;
BiomeStorage::BiomeStorage(){}

void BiomeStorage::Load(){
    std::cout << "[Biome Storage] Loading \n";
    std::string folderPath = "/Users/hayyan/Desktop/Repos/CPPEngine/Rewrite/src/Assets/JsonFiles/WorldGeneration/Biomes";


   for (const auto& entry : std::filesystem::directory_iterator(folderPath)){
        std::ifstream file(entry.path());

        if(!file.is_open()){
            std::cout << "[Structure Storage] Failed to open file \n";
            continue;
        }

        nlohmann::json data;
        file >> data;
        Biome biome;
        
        biome.SetName(data["name"].get<std::string>());
        biome.SetType(data["type"].get<BiomeType>());
        biome.SetTempreture(data["Climate"]["tempreture"].get<float>());
        biome.SetVegitation(data["Climate"]["vegitation"].get<float>());
        biome.SetBlockPallet(data["TerrainBlocks"]["blockPallet"].get<std::vector<int>>());
        biome.SetDecorationPallet(data["TerrainBlocks"]["foliageBlocks"].get<std::unordered_map<std::string, int>>());

        if(biome.GetType() == BiomeType::Ocean){
            biomes[BiomeType::Ocean].push_back(biome);
        }
        else if(biome.GetType() == BiomeType::Coast){
            biomes[BiomeType::Coast].push_back(biome);
        }
        else{
            biomes[BiomeType::Island].push_back(biome);
        }
        std::cout << "[Biome Storage] loaded {" << biome.GetName() << "} \n";
    }
}


//Need to access the biome 
Biome* BiomeStorage::GetBiome(BiomeType type, glm::vec2 climate){
    auto it = biomes.find(type);

    if (it == biomes.end() || it->second.empty())
        return nullptr;

    Biome* closestBiome = nullptr;
    float closestDistance = FLT_MAX;

    for (Biome& biome : it->second)
    {
        glm::vec2 difference = climate - glm::vec2(
            biome.GetTempreture(),
            biome.GetVegitation()
        );

        float distance = glm::dot(difference, difference);

        if (distance < closestDistance)
        {
            closestDistance = distance;
            closestBiome = &biome;
        }
    }

    return closestBiome;
}