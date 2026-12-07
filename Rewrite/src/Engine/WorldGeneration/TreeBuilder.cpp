#include <TreeBuilder.hpp>
#include <WorldGeneratorRework.hpp>

TreeBuilder::TreeBuilder(){}

void TreeBuilder::BuildTree(std::string treeName, Chunk& chunk, glm::vec3 voxelPos){

    //Need to get what tree needs to be built from the storagee
    //Then need to spawn the AABB to see if it collides with any other tree
    TreeStructure* tree = StructureStorage::GetStructure(treeName);

    glm::vec3 voxelWorldPos = voxelPos + chunk.grid.GetWorldPosition();
    AABB treeCollider(voxelWorldPos, glm::vec3(tree->GetWidth(), tree->GetHeight(), tree->GetWidth()));

    bool canSpawn = true;
    //need to check if the collider collides with any other collider in the chunk if so dont add it
    for(int i = 0; i < chunk.aabbsInChunk.size(); i++){
        if(treeCollider.IsColliding(&chunk.aabbsInChunk[i])){
            canSpawn = false;
        }
    }

    //if its not colliding with any other collider start building the tree structure
    if(canSpawn == true){
        chunk.aabbsInChunk.push_back(treeCollider);
        BuildTrunk(chunk, tree, voxelPos);
    }
}

//This is where the base of the tree will be built
//Also the branches can be randomly selected
void TreeBuilder::BuildTrunk(Chunk& chunk, TreeStructure* tree, glm::vec3 voxelPos){

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> heightDist(tree->GetHeight() - 4, tree->GetHeight());

    int randomHeight = heightDist(gen);

    //need to place a trunk block until it reaches tree height
    for(int i = 0; i < randomHeight; i++){

        int voxelIndex = voxelPos.x + chunk.grid.GetWidth() * (voxelPos.z + chunk.grid.GetDepth() * (voxelPos.y + i));
        chunk.grid.GetVoxels()[voxelIndex] = tree->GetWoodBlockId();

        if(i == randomHeight - 1){
            BuildCanopy(chunk, tree, glm::vec3(voxelPos.x, voxelPos.y + i, voxelPos.z));
        }
        else if(i > 3 && i <= randomHeight - 2 && tree->GetCanBranch()){
            //will build a branch to the right
            std::uniform_int_distribution<> branchDist(0, 100);

            int randomBranch = branchDist(gen);

            glm::vec3 branchRoot(voxelPos.x, voxelPos.y + i, voxelPos.z);

            if(randomBranch < 60){
                continue;
            }

            if(randomBranch < 70){
                BuildBranch(chunk, tree, branchRoot, glm::vec3(1, 0, 0));
            }
            else if(randomBranch < 80){
                BuildBranch(chunk, tree, branchRoot, glm::vec3(-1, 0, 0));
            }
            else if(randomBranch < 90){
                BuildBranch(chunk, tree, branchRoot, glm::vec3(0, 0, 1));
            }
            else{
                BuildBranch(chunk, tree, branchRoot, glm::vec3(0, 0, -1));
            }
        }
    }
}

void TreeBuilder::BuildBranch(Chunk& chunk, TreeStructure* tree, glm::vec3 rootPos, glm::vec3 direction){
    for(int i = 0; i <= tree->GetWidth(); i++){

        glm::vec3 branchPos = rootPos + (float(i) * direction);
        VoxelGrid* structureChunk;
        //Need to get neighbour chunk to place block
        glm::vec3 chunkOffSet(0, 0, 0);

        if(i == tree->GetWidth()){
            BuildCanopy(chunk, tree, branchPos);
            continue;
        }

        if(branchPos.x >= chunk.grid.GetWidth()){
            chunkOffSet.x = 16;
        }
        else if(branchPos.x < 0){
            chunkOffSet.x = -16;
        }
  
        if(branchPos.z >= chunk.grid.GetDepth()){
            chunkOffSet.z = 16;
        }
        else if(branchPos.z < 0){
            chunkOffSet.z = -16;
        }

        if(chunkOffSet.x != 0 || chunkOffSet.z != 0){
            structureChunk = WorldGeneratorRework::GetChunk(chunk.grid.GetWorldPosition() + chunkOffSet);
            branchPos -= chunkOffSet;
        }
        else{
            structureChunk = &chunk.grid;
        }

        int voxelIndex = branchPos.x + structureChunk->GetWidth() * (branchPos.z + structureChunk->GetDepth() * (branchPos.y));
        structureChunk->GetVoxels()[voxelIndex] = tree->GetWoodBlockId();
    }
}

void TreeBuilder::BuildCanopy(Chunk& chunk, TreeStructure* tree, glm::vec3 rootPos){

    //itterate through each canopy block and place them inside the chunk
    //need to check if the block goes outside the current chunk get the neighbour chunk and add it
    for (const auto& [position, blockID] : tree->GetBlocks())
    {
        std::stringstream ss(position);
        VoxelGrid* structureChunk;
        float x, y, z;
        char comma;
        ss >> x >> comma >> y >> comma >> z;
        glm::vec3 leafVoxelPos = glm::vec3(x, y, z) + rootPos;

        //Need to get neighbour chunk to place block
        glm::vec3 chunkOffSet(0, 0, 0);

        if(leafVoxelPos.x >= chunk.grid.GetWidth()){
            chunkOffSet.x = 16;
        }
        else if(leafVoxelPos.x < 0){
            chunkOffSet.x = -16;
        }
  
        if(leafVoxelPos.z >= chunk.grid.GetDepth()){
            chunkOffSet.z = 16;
        }
        else if(leafVoxelPos.z < 0){
            chunkOffSet.z = -16;
        }

        if(chunkOffSet.x != 0 || chunkOffSet.z != 0){
            structureChunk = WorldGeneratorRework::GetChunk(chunk.grid.GetWorldPosition() + chunkOffSet);
            leafVoxelPos -= chunkOffSet;
        }
        else{
            structureChunk = &chunk.grid;
        }

        int voxelIndex = leafVoxelPos.x + structureChunk->GetWidth() * (leafVoxelPos.z + structureChunk->GetDepth() * (leafVoxelPos.y));
        structureChunk->GetVoxels()[voxelIndex] = tree->GetLeavesId();
    }
}