#include <VoxelStorage.hpp>

std::unordered_map<unsigned int, Voxel> VoxelStorage::voxels;
VoxelStorage::VoxelStorage(){}

void VoxelStorage::Load(){

    std::string folderPath = "/Users/hayyan/Desktop/Repos/CPPEngine/Rewrite/src/Assets/JsonFiles/WorldGeneration/Blocks";

    std::cout << "-------------------- \n";

    for (const auto& entry : std::filesystem::directory_iterator(folderPath)){
        std::ifstream file(entry.path());

        if(!file.is_open()){
            std::cout << "[Voxel Storage] Failed to open file \n";
            continue;
        }

        nlohmann::json data;
        file >> data;

        Voxel voxel;

        voxel.SetName(data["name"].get<std::string>());
        voxel.SetId(data["id"].get<unsigned int>());
        voxel.SetTextureIds(data["textureIds"].get<std::vector<unsigned int>>());
        voxel.SetType(data["blockType"].get<VoxelType>());
        voxel.SetVoxelMesh(data["blockMesh"].get<std::string>());
        voxel.SetIsCullable(data["cullable"].get<bool>());

        voxels.emplace(voxel.GetId(), voxel);
        std::cout << "[Voxel Storage] Loading {" << voxel.GetName() << "} \n";
    }

    
    std::cout << "-------------------- \n";
}

Voxel* VoxelStorage::GetVoxel(unsigned int id){
    if(voxels.find(id) != voxels.end()){
        return &voxels.at(id);
    }
    else{
        return &voxels.at(0);
    }
}