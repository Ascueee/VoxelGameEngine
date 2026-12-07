#include <TerrainBuilder.hpp>
#include <WorldGeneratorRework.hpp>

FastNoise TerrainBuilder::tempreture;
FastNoise TerrainBuilder::vegitation;
FastNoise TerrainBuilder::mountainess;
FastNoise TerrainBuilder::islandness;
FastNoise TerrainBuilder::errosion;
FastNoise TerrainBuilder::decoration;
FastNoise TerrainBuilder::treePlacement;
thread_local BiomeType TerrainBuilder::currentBiomeType;
int TerrainBuilder::baseTerrainHeight = 50;
int TerrainBuilder::baseWaterHeight = 70;
TerrainBuilder::TerrainBuilder(){}

//TODO::: REWORK BIOME AND TERRAIN SHAPING
//MAKE THEM INDEPENDENT
//TERRAIN SHAPING WILL GO FIRST - Islandness determines if its an deep ocean, ocean, coast, inland, or very inland
//Mountainess terrain shapes if there are large mountains or not
//errosion smoothens terrain

//Tempreture
//will go into selecting the biome and not affect terrain generation just the blocks, decoration, and structures(foliage, dungeons, etc)
void TerrainBuilder::Load(){
    islandness.SetNoiseType(FastNoise::Perlin);
    islandness.SetSeed(12345 + 1000);
    islandness.SetFrequency(0.0001);

    mountainess.SetNoiseType(FastNoise::Perlin);
    mountainess.SetSeed(12345 + 11000);
    mountainess.SetFrequency(0.000001);

    errosion.SetNoiseType(FastNoise::Perlin);
    errosion.SetSeed(12345 + 1300);
    errosion.SetFrequency(0.00001);

    tempreture.SetNoiseType(FastNoise::Perlin);
    tempreture.SetSeed(12345 + 1400);
    tempreture.SetFrequency(0.001);

    vegitation.SetNoiseType(FastNoise::Perlin);
    vegitation.SetSeed(12345 + 1400);
    vegitation.SetFrequency(0.00001);

    decoration.SetNoiseType(FastNoise::Perlin);
    decoration.SetSeed(12345 + 1600);
    decoration.SetFrequency(0.01);

    treePlacement.SetNoiseType(FastNoise::Perlin);
    treePlacement.SetSeed(12345 + 1900);
    treePlacement.SetFrequency(0.01);
}

//will use noise to generate the terrain depending on the biome and noise generated based on the chunk world pos
Chunk TerrainBuilder::GenerateTerrain(Chunk& chunk){
    TerrainShape(chunk);
    TerrainWaterLevel(chunk);
    return chunk;
}

//The chunk will be shaped first using islandess(low negative values - deep ocean, low - ocean, -)
void TerrainBuilder::TerrainShape(Chunk& chunk){

    for(int voxel = 0; voxel < chunk.grid.GetVoxels().size(); voxel++){
        int x = voxel % chunk.grid.GetWidth();
        int y = voxel / (chunk.grid.GetWidth() * chunk.grid.GetWidth());
        int z = (voxel / chunk.grid.GetWidth()) % chunk.grid.GetWidth();

        //bounds checking because only want to generate noise for the middle secion of the terrain that will be affected by noise
        //Dont want to itterate through each voxel when not needed to
        if(y > (baseTerrainHeight + (100 + 50 + 80)))
            continue;
        else if(y < baseTerrainHeight){
            chunk.grid.GetVoxels()[voxel] = VoxelStorage::GetVoxel(3)->GetId();
            continue;
        }

        //need to get blockWorldPos and use that to generate noise using the noise generator
        float blockWorldPosX = x + chunk.grid.GetWorldPosition().x;
        float blockWorldPosZ = z + chunk.grid.GetWorldPosition().z;

        float islandnessNoise = islandness.GetNoise(blockWorldPosX, blockWorldPosZ);
        float mountainNoise = mountainess.GetNoise(blockWorldPosX, blockWorldPosZ);
        float errosionNoise = errosion.GetNoise(blockWorldPosX, blockWorldPosZ);

        //Biome Storage needs to store three types of biomes, Oceans, Coasts, Islands
        //depending on the noise the biome will be picked
        //Spawn ocean biome
        if(islandnessNoise <= -0.4){
            currentBiomeType = BiomeType::Ocean;
        }
        //coast and beach biomes
        else if(islandnessNoise > -0.4 && islandnessNoise <= 0.4){
            currentBiomeType = BiomeType::Coast;

        }
        //inland biomes
        else if(islandnessNoise > 0.5 && islandnessNoise <= 1.0){
            currentBiomeType = BiomeType::Island;

        }

        float tempretureNoise = tempreture.GetNoise(blockWorldPosX, blockWorldPosZ);
        float vegitationNoise = vegitation.GetNoise(blockWorldPosX, blockWorldPosZ);

        Biome* biome = BiomeStorage::GetBiome(currentBiomeType, glm::vec2(tempretureNoise, vegitationNoise));
        int terrainHeight = baseTerrainHeight + (glm::abs(islandnessNoise) * 100) + (mountainNoise * 50) - glm::abs(errosionNoise * 80);

        if(y < terrainHeight){
            chunk.grid.GetVoxels()[voxel] = biome->GetBlockPallet()[0];

        }
        //second block pallet 
        else if( y < terrainHeight - 1){
            chunk.grid.GetVoxels()[voxel] = biome->GetBlockPallet()[1];
        }
        else if(y < terrainHeight - 2){
            chunk.grid.GetVoxels()[voxel] = biome->GetBlockPallet()[2];
        }
        else{
            chunk.grid.GetVoxels()[voxel] = VoxelStorage::GetVoxel(0)->GetId();
        }
    }
}

//TODO:: add AABBs to chunk in GenerateTerrain to represent chunk Colliders
//TODO::Then need to get a structure and generate an AABB to check if that structure collides with any AABBs already in the chunk
void TerrainBuilder::TerrainDecorations(Chunk& chunk){
    //Need to use noise to determine where it can spawn in the world
    for(int voxel = 0; voxel < chunk.grid.GetVoxels().size(); voxel++){
        int x = voxel % chunk.grid.GetWidth();
        int y = voxel / (chunk.grid.GetWidth() * chunk.grid.GetWidth());
        int z = (voxel / chunk.grid.GetWidth()) % chunk.grid.GetWidth();

        //bounds checking because only want to generate noise for the middle secion of the terrain that will be affected by noise
        //Dont want to itterate through each voxel when not needed to
        if(y > (baseTerrainHeight + (100 + 50 + 80)))
            continue;
        
        
        //need to get blockWorldPos and use that to generate noise using the noise generator
        float blockWorldPosX = x + chunk.grid.GetWorldPosition().x;
        float blockWorldPosZ = z + chunk.grid.GetWorldPosition().z;

        float tempretureNoise = tempreture.GetNoise(blockWorldPosX, blockWorldPosZ);
        float vegitationNoise = vegitation.GetNoise(blockWorldPosX, blockWorldPosZ);

        Biome* biome = BiomeStorage::GetBiome(currentBiomeType, glm::vec2(tempretureNoise, vegitationNoise));

        //after placing terrain blocks place the foliage using vegitation noise so dont have to generate noise again
        float decorationSelection = decoration.GetNoise(blockWorldPosX, blockWorldPosZ);
        float treeNoise = treePlacement.GetNoise(blockWorldPosX, blockWorldPosZ);

        //std::cout << "Decoration noise { " << decorationSelection << "} \n";
        unsigned int blockBelow = x + chunk.grid.GetWidth() * (z + chunk.grid.GetWidth() * (y - 1));
        //need to check if the current block is air if its solid cant place decoration blocks here
        if(VoxelStorage::GetVoxel(chunk.grid.GetVoxels()[voxel])->GetType() == VoxelType::AIRVOXEL && 
            VoxelStorage::GetVoxel(chunk.grid.GetVoxels()[blockBelow])->GetType() == VoxelType::SOLIDVOXEL &&
            decorationSelection >= 0){
            //std::cout << "[Terrain Builder] placing foliage at {" << decorationSelection << "} \n";
            chunk.grid.GetVoxels()[voxel] = biome->GetDecorationBlock(decorationSelection);
        }
        
        if(VoxelStorage::GetVoxel(chunk.grid.GetVoxels()[voxel])->GetType() == VoxelType::AIRVOXEL && 
                VoxelStorage::GetVoxel(chunk.grid.GetVoxels()[blockBelow])->GetType() == VoxelType::SOLIDVOXEL && 
            treeNoise > 0.5f){
            TreeBuilder::BuildTree("Oak Tree", chunk, glm::vec3(x, y, z));
            //std::cout << "[Terrain Builder] placing Structure at {" << decorationSelection << "} \n";
        }
    }

}

void TerrainBuilder::TerrainWaterLevel(Chunk& chunk){
    for(int voxel = 0; voxel < chunk.grid.GetVoxels().size(); voxel++){
        int y = voxel / (chunk.grid.GetWidth() * chunk.grid.GetWidth());

        if(y > baseWaterHeight)
            continue;

            if(VoxelStorage::GetVoxel(chunk.grid.GetVoxels()[voxel])->GetType() != VoxelType::SOLIDVOXEL)
                chunk.grid.GetVoxels()[voxel] = VoxelStorage::GetVoxel(4)->GetId();
    }
}

