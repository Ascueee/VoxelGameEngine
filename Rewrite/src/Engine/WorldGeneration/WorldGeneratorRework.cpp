#include <WorldGeneratorRework.hpp>

std::unordered_map<glm::vec3, Chunk, Vec3Hash> WorldGeneratorRework::chunkCache;
std::vector<std::thread> WorldGeneratorRework::worldThreads;
int WorldGeneratorRework::renderDistence = 12;
int WorldGeneratorRework::chunkWidth = 16;
int WorldGeneratorRework::chunkHeight = 256;
int WorldGeneratorRework::voxelSize = 1;
WorldGeneratorRework::WorldGeneratorRework(){}

//Need populate the cache for the world with VoxelGrids based on render distence
//Then need to feed the chunk to terrain builder which will build the chunk based on the biome
void WorldGeneratorRework::GenerateWorld(glm::vec3 anchorPos){
    std::cout << "--------------------------------------\n";
    //Converts the anchor from world position to chunk positions
    glm::vec3 terrainPos = WorldPosToTerrainPos(anchorPos);

    //creates the world generation bounds(only renderale chunks will be seen)
    glm::vec3 terrainMaxBounds = glm::vec3(terrainPos.x + renderDistence, 0.0f, terrainPos.z + renderDistence);
    glm::vec3 terrainMinBounds = glm::vec3(terrainPos.x - renderDistence, 0.0f, terrainPos.z - renderDistence);

    //for threading need to find out how many chunks each thread needs to handle
    int threadMax = (renderDistence * renderDistence) / 3;
    int currentThread = 0;
    int chunkCounter = 0;
    //Generates the chunks inside the render distence
    for(int x = -renderDistence; x < renderDistence; x++){
        for(int z = -renderDistence; z < renderDistence; z++){

            //Calculates the chunks position based on the anchor and current render distence
            glm::vec3 chunkPosition = glm::vec3(terrainPos.x + x, 0.0f, terrainPos.z + z);
            //Converts the chunks terrain position to WorldPosition to use in rendering identitfy where it is in the game engine
            glm::vec3 chunkWorldPosition = glm::vec3(chunkPosition.x * chunkWidth * voxelSize, 0.0f, chunkPosition.z * chunkWidth * voxelSize);

            //Checks if the chunk is already in the cache if it is dont create a new chunk
            if(chunkCache.find(chunkWorldPosition) != chunkCache.end()){
                std::cout << "[WorldGeneratorReWork] Chunk Already Loaded \n";
                continue;
            }
            
            //Creates chunk and adds it to the list
            Chunk chunk;
            chunkCache.emplace(chunkWorldPosition, chunk);
        }
    }

    for(auto& [chunkWorldPosition, chunk] : chunkCache){

        if(worldThreads.size() >= 7){
            JoinThreads();
        }

        worldThreads.emplace_back(&WorldGeneratorRework::GenerateChunk, chunkWorldPosition, std::ref(chunk));
    }
    JoinThreads(); 


    //Decoration pass
    for(auto& [chunkWorldPosition, chunk] : chunkCache){
        //Need to go through each chunk now its generated need to generate structures
        //TODO:: when a aabb needs to collide with chunks in the WorldGenerator need to retrieve the chunk that current AABB is in
        //Then need to check all the AABBs in that chunk to see if it collides
        //This is to skip checking all the chunks

        //If the chunk is already built skip no generation needs to be done
        if(chunk.grid.GetNeedUpdate() == false)
            continue;
        
        if(worldThreads.size() >= 7){
            JoinThreads();
        }

        worldThreads.emplace_back(&TerrainBuilder::TerrainDecorations, std::ref(chunk));
    }

    JoinThreads();

    //Generates the mesh of the chunk
    for(auto& [chunkWorldPosition, chunk] : chunkCache){
        //Need to go through each chunk now its generated need to generate structures
        //TODO:: when a aabb needs to collide with chunks in the WorldGenerator need to retrieve the chunk that current AABB is in
        //Then need to check all the AABBs in that chunk to see if it collides
        //This is to skip checking all the chunks

        //If the chunk is already built skip no generation needs to be done
        if(chunk.grid.GetNeedUpdate() == false)
            continue;
        chunk.grid.GenerateMesh();
        ChunkRenderer::LoadMesh(*chunk.grid.GetTerrainMesh());
        //Renderer::LoadMesh(*chunk.grid.GetTerrainMesh());
        DebugRenderer::LoadAABB(chunk.chunkCollider.GetMesh());

        //REMEMBER DELETE LATER
        for(int i = 0; i < chunk.aabbsInChunk.size(); i++){
            DebugRenderer::LoadAABB(chunk.aabbsInChunk[i].GetMesh());
        }
    }
}


void WorldGeneratorRework::GenerateChunk(glm::vec3 chunkWorldPos, Chunk& chunk){
    //Terrain generation pass this is where if the voxelgrid is not loaded yet the terrain gets generated
    //the generation happens through a TerrainBuilder class
    chunk.grid.SetDimensions(chunkWidth, chunkHeight, chunkWidth);
    chunk.grid.SetWorldPosition(chunkWorldPos);
    chunk.grid.SetNeedUpdate(true);
    chunk.chunkCollider = AABB(chunkWorldPos, glm::vec3(chunk.grid.GetWidth(), chunk.grid.GetHeight(), chunk.grid.GetDepth()));
    chunk = TerrainBuilder::GenerateTerrain(chunk);   
}

void WorldGeneratorRework::GenerateMesh(Chunk& chunk){
    chunk.grid.GenerateMesh();
}

void WorldGeneratorRework::JoinThreads(){
    for (auto& thread : worldThreads)
    {
        thread.join();
    }
    worldThreads.clear();
}

void WorldGeneratorRework::GeometryPass(){
    for(auto& [chunkWorldPosition, chunk] : chunkCache){
        ChunkRenderer::GeometryPass(*chunk.grid.GetTerrainMesh(), chunkWorldPosition);
        //Renderer::GeometryPassChunk(*chunk.grid.GetTerrainMesh(), chunkWorldPosition);
    }   
}

void WorldGeneratorRework::ForwardPass(){
    for(auto& [chunkWorldPosition, chunk] : chunkCache){
        //Renderer::ForwardPassChunk(*chunk.grid.GetTerrainMesh(), chunkWorldPosition);
        DebugRenderer::DrawAABB(chunk.chunkCollider.GetMesh(), &chunk.chunkCollider, glm::vec3(1, 0, 0));

        for(int i = 0; i < chunk.aabbsInChunk.size(); i++){
            DebugRenderer::DrawAABB(chunk.aabbsInChunk[i].GetMesh(), &chunk.aabbsInChunk[i], glm::vec3(0, 1, 0));
        }
    } 
}

glm::vec3 WorldGeneratorRework::WorldPosToTerrainPos(glm::vec3 worldPos){
    worldPos = glm::vec3(worldPos.x / voxelSize, worldPos.y / voxelSize, worldPos.z / voxelSize);
    glm::vec3 terrainPos = glm::vec3(std::floor(worldPos.x / chunkWidth), 0.0f, std::floor(worldPos.z / chunkWidth));

    return terrainPos;
}

VoxelGrid* WorldGeneratorRework::GetChunk(glm::vec3 chunkWorldPos){
    if(chunkCache.find(chunkWorldPos) != chunkCache.end()){
        return &chunkCache.at(chunkWorldPos).grid;
    }
    else{
        Chunk newChunk;

        newChunk.grid.SetDimensions(chunkWidth, chunkHeight, chunkWidth);
        newChunk.grid.SetWorldPosition(chunkWorldPos);
        Chunk& cached = chunkCache.emplace(chunkWorldPos, newChunk).first->second;
        TerrainBuilder::GenerateTerrain(cached);

        return &cached.grid;
    }
}