#include <WorldGeneratorThread.hpp>

int WorldGeneratorThread::chunkWidth = 16;
int WorldGeneratorThread::chunkHeight = 256;
int WorldGeneratorThread::voxelSize = 1;
int WorldGeneratorThread::renderDistence = 20;
glm::vec3 WorldGeneratorThread::anchorPos;
glm::vec3 WorldGeneratorThread::previousPos;
bool WorldGeneratorThread::inTerrainGeneration = true;
int WorldGeneratorThread::maxThreads = 6;
std::unordered_map<glm::vec3, Chunk, Vec3Hash> WorldGeneratorThread::chunkCache;
std::vector<glm::vec3> WorldGeneratorThread::chunksMeshQue;
std::vector<std::thread> WorldGeneratorThread::generatorWorkerThreads;
std::mutex WorldGeneratorThread::chunkMutex;
std::thread WorldGeneratorThread::mainGeneratorThread;
std::atomic<bool> WorldGeneratorThread::isRunningThread = false;
WorldGeneratorThread::WorldGeneratorThread(){}

void WorldGeneratorThread::Load(){
    TerrainBuilder::Load();
}

void WorldGeneratorThread::StartGeneratorThread(){
    //Need to start the thread here
    isRunningThread = true;
    mainGeneratorThread = std::thread(RunGeneratorThread);
}

void WorldGeneratorThread::RunGeneratorThread(){
    while(isRunningThread == true){
        GenerateWorld();
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}

//Need to generate the chunks surrounding the anchor position
//On the first generation need to generate all the chunks
//BUT on the second generation need to only generate new chunks on the edge
//And derender chunks outside the render distence
//Use dictionary for quick storage/retrieval of chunks
//DONT KEEP CHUNKS IN THE DICTIONARY THAT ARE NOT RENDERED ANYMORE WASTE OF RAM SPACE
//CAN CHECK BY USING ITS STORED POSITION KEY AND CHECKING ITS OUTSIDE THE RANGE
//DONT USE A DOUBLE FOR LOOP TRY TO GET IT IN ONE FOR LOOP LIKE THE VOXEL GRID AND MESH GEN
void WorldGeneratorThread::GenerateWorld(){
    //For generating chunks
    //Need to find the terrain boarder
    //Then need to itterate through the chunks between the min and max because it makes like a collider
    //The terrainBounds is determined by renderDistence
    //If the chunks are already in the cache and are generated skip generating them
    //This should only generate chunks on the edges

    if(anchorPos != previousPos){
        inTerrainGeneration = true;
        previousPos = anchorPos;
    }


    if(inTerrainGeneration == false){
        return;
    }

    //std::cout << "[WorldGeneratorThread] Generating Terrain...\n";

    glm::vec3 anchorTerrainPos = GameWorldPosToTerrainWorld(anchorPos);

    //Goes through each chunk and generates the terrain needed in the renderDistence
    for(int x = -renderDistence; x < renderDistence; x++){
        for(int z = -renderDistence; z < renderDistence; z++){

            //Calculates the chunks position based on the anchor and current render distence
            glm::vec3 chunkPosition = glm::vec3(anchorTerrainPos.x + x, 0.0f, anchorTerrainPos.z + z);

            //Converts the chunks terrain position to WorldPosition to use in rendering identitfy where it is in the game engine
            glm::vec3 chunkWorldPosition = glm::vec3(chunkPosition.x * chunkWidth * voxelSize, 0.0f, chunkPosition.z * chunkWidth * voxelSize);

            //need to check if the chunk is outside the current render distence if so delete it from cache
            glm::vec3 terrainMaxBounds = glm::vec3((anchorTerrainPos.x + renderDistence) * chunkWidth * voxelSize, 0.0f, (anchorTerrainPos.z + renderDistence) * chunkWidth * voxelSize);
            glm::vec3 terrainMinBounds = glm::vec3((anchorTerrainPos.x - renderDistence) * chunkWidth * voxelSize, 0.0f, (anchorTerrainPos.z - renderDistence) * chunkWidth * voxelSize);

            //erases chunks if its outside the rendering bounds
            if(chunkWorldPosition.x > terrainMaxBounds.x || chunkWorldPosition.z > terrainMaxBounds.z ||
                chunkWorldPosition.x < terrainMinBounds.x || chunkWorldPosition.z < terrainMinBounds.z){
                    //std::cout << "[WorldGeneratorThread] current chunk outside bounds delete chunk \n";
                    continue;
            }

            //If its already in the cache dont add it to the chunkCache
            if(chunkCache.find(chunkWorldPosition) != chunkCache.end()){
                //std::cout << "[WorldGeneratorThread] chunk in Cache \n";
                continue;
            }

            Chunk chunk;
            chunk.grid.SetWorldPosition(chunkWorldPosition);
            chunk.grid.SetDimensions(chunkWidth, chunkHeight, chunkWidth);
            chunk.chunkCollider = AABB(chunkWorldPosition, glm::vec3(chunk.grid.GetWidth(), chunk.grid.GetHeight(), chunk.grid.GetDepth()));
            {
                std::lock_guard<std::mutex> lock(chunkMutex);
                chunkCache.emplace(chunkWorldPosition, chunk);
            }
        }
    }

    //Need to dispatch threads for each of these steps

    //Generates terrain shape/biome selection
    for(auto& [chunkPosition, chunk] : chunkCache){

        if(chunk.isGenerated == true){
            continue;
        }

        generatorWorkerThreads.emplace_back(&GenerateChunkTerrain, std::ref(chunk));

        if(generatorWorkerThreads.size() > maxThreads){
            JoinThreads();
        }
        //TerrainBuilder::GenerateTerrain(chunk);
    }

    JoinThreads();

    //Checks what chunks can be built fully with decorations 
    std::vector<Chunk*> toBuild; 
    for(auto& [chunkPosition, chunk] : chunkCache){
        if(chunk.isMeshGenerated == true){
            continue;
        }

        //Checks if the chunk is outside renderdistence if so dont build
        glm::vec3 offset = GameWorldPosToTerrainWorld(chunkPosition) - anchorTerrainPos;
        if(offset.x < -renderDistence || offset.x >= renderDistence ||
           offset.z < -renderDistence || offset.z >= renderDistence){
            continue; 
        }

        toBuild.push_back(&chunk);
    }

    for(Chunk* chunk : toBuild){
        generatorWorkerThreads.emplace_back(&GenerateChunkDecorationAndMesh, std::ref(*chunk));

        if(generatorWorkerThreads.size() > maxThreads){
            JoinThreads();
        }
    }

    JoinThreads();

    //NEED TO ADD CHUNKMESHQUE
    //So I would need to loop over each chunk again and lock it and add it to he render que?
    //Mutex lock to stop chunkMeshQue when in worker thread from corrupting data
    std::lock_guard<std::mutex> lock(chunkMutex);
    chunksMeshQue.clear();
    for(auto& [chunkPosition, chunk] : chunkCache){
        if(chunk.canRender == false && chunk.isMeshGenerated == true){
            chunksMeshQue.push_back(chunkPosition);
        }
    }

    inTerrainGeneration = false;
}

void WorldGeneratorThread::GenerateChunkTerrain(Chunk& chunk){
    TerrainBuilder::GenerateTerrain(chunk);
}

void WorldGeneratorThread::GenerateChunkDecorationAndMesh(Chunk& chunk){
    TerrainBuilder::TerrainDecorations(chunk);
    chunk.isGenerated = true;

    if(chunk.isMeshGenerated == false){
        chunk.grid.GenerateMesh();
        chunk.isMeshGenerated = true;
    }
}

//Goes through each chunk and checks if they are generated if so start loading their meshes
void WorldGeneratorThread::LoadChunkMeshes(){
    std::lock_guard<std::mutex> lock(chunkMutex);

    //Only upload four chunks per frame to not slow down gameplay uploading all chunks
    for(int i = 0; i < 4 && chunksMeshQue.empty() == false; i++){
        auto chunkItterator = chunkCache.find(chunksMeshQue.back());
        chunksMeshQue.pop_back();
        if(chunkItterator == chunkCache.end()) continue;

        ChunkRenderer::LoadMesh(*chunkItterator->second.grid.GetTerrainMesh());
        chunkItterator->second.canRender = true;
    }
}

void WorldGeneratorThread::GeometryPass(){

    std::lock_guard<std::mutex> lock(chunkMutex);

    for(auto& [chunkPosition, chunk] : chunkCache){
        //That means their mesh is not generated and cannot render
        if(chunk.canRender == false){
            continue;
        }

        ChunkRenderer::GeometryPass(*chunk.grid.GetTerrainMesh(), chunk.grid.GetWorldPosition());
    }
}

//If there are more then the max amount of threads wait for them join before continuing
void WorldGeneratorThread::JoinThreads(){
    for(auto& thread : generatorWorkerThreads){
        thread.join();
    }

    generatorWorkerThreads.clear();
}

void WorldGeneratorThread::JoinGeneratorThread(){
    isRunningThread = false;
    mainGeneratorThread.join();
}

//Sets the position the world generator revolvs around over for generation and rendering
void WorldGeneratorThread::SetAnchorPos(glm::vec3 anchorPos){
    WorldGeneratorThread::anchorPos = anchorPos;
}

//Converts a position from the game world to the chunkCoordinate its at
glm::vec3 WorldGeneratorThread::GameWorldPosToTerrainWorld(glm::vec3 worldPos){
    worldPos = glm::vec3(worldPos.x / voxelSize, worldPos.y / voxelSize, worldPos.z / voxelSize);
    glm::vec3 terrainPos = glm::vec3(std::floor(worldPos.x / chunkWidth), 0.0f, std::floor(worldPos.z / chunkWidth));

    return terrainPos;
}

VoxelGrid* WorldGeneratorThread::GetChunk(glm::vec3 chunkWorldPos){
    std::lock_guard<std::mutex> lock(chunkMutex);
    if(chunkCache.find(chunkWorldPos) != chunkCache.end()){
        return &chunkCache.at(chunkWorldPos).grid;
    }
    else{
        Chunk newChunk;

        newChunk.grid.SetDimensions(chunkWidth, chunkHeight, chunkWidth);
        newChunk.grid.SetWorldPosition(chunkWorldPos);
        chunkCache.emplace(chunkWorldPos, newChunk);
        TerrainBuilder::GenerateTerrain(chunkCache.at(chunkWorldPos));
        chunkCache.at(chunkWorldPos).isGenerated = true;
        chunkCache.at(chunkWorldPos).canRender = false;
        return &chunkCache.at(chunkWorldPos).grid;
    }
}