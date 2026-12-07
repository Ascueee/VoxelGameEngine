#include <VoxelGrid.hpp>
#include "WorldGeneratorRework.hpp"
VoxelGrid::VoxelGrid(){}


void VoxelGrid::SetDimensions(unsigned int width, unsigned int height, unsigned int depth){
    this->width = width;
    this->height = height;
    this->depth = depth;

    voxels.resize(width * height * depth, 0);
}

//Will go through each block in the voxel array and check the mesh needs culling
//if not Build the mesh of the face
void VoxelGrid::GenerateMesh(){
    terrainMesh.GetVertices().clear();
    terrainMesh.GetIndices().clear();

    for(int voxel = 0; voxel < voxels.size(); voxel++){
        int voxelX = voxel % width;
        int voxelY = voxel / (width * width);
        int voxelZ = (voxel / width) % width;

        Voxel* currentVoxel = VoxelStorage::GetVoxel(voxels[voxel]);

        //Need to retireve the voxel mesh. The voxel mesh is based from the voxel json
        //std::cout << "[VoxelGrid] This is the current mesh {" << currentVoxel->GetVoxelMesh() << "} \n";
        BlockMesh* blockMesh = BlockModelStorage::GetBlockModel(currentVoxel->GetVoxelMesh());
        

        //if its cullable check the voxels neighbours
        //if there is no neighbour render, if there is a neighbour voxel dont render
        if(currentVoxel->GetType() == VoxelType::AIRVOXEL)
            continue;
        
        //This means that the voxel is not air so now I need to check if the block is cullable
        //NEED TO ADD NEIGHBOUR CULLING
        if(currentVoxel->GetIsCullable() == false){
            //BuildMesh(blockMesh, currentVoxel->GetId(), glm::vec3(voxelX, voxelY, voxelZ), VoxelFace::FRONTFACE);
            //BuildMesh(blockMesh, currentVoxel->GetId(), glm::vec3(voxelX, voxelY, voxelZ), VoxelFace::BACKFACE);
            BuildMesh(blockMesh, currentVoxel->GetId(), glm::vec3(voxelX, voxelY, voxelZ), VoxelFace::TOPFACE);
            BuildMesh(blockMesh, currentVoxel->GetId(), glm::vec3(voxelX, voxelY, voxelZ), VoxelFace::BOTTOMFACE);
            //BuildMesh(blockMesh, currentVoxel->GetId(), glm::vec3(voxelX, voxelY, voxelZ), VoxelFace::RIGHTFACE);
            //BuildMesh(blockMesh, currentVoxel->GetId(), glm::vec3(voxelX, voxelY, voxelZ), VoxelFace::LEFTFACE);
            continue;
        }

        //Generates the top and bottom for all blocks under the height
        if(voxelY < height - 1){
            unsigned int blockAbove = voxelX + width * (voxelZ + width * (voxelY + 1));
            if(VoxelStorage::GetVoxel(voxels[blockAbove])->GetType() == VoxelType::AIRVOXEL 
            || VoxelStorage::GetVoxel(voxels[blockAbove])->GetType() == VoxelType::FOLIAGEVOXEL){
                BuildMesh(blockMesh, currentVoxel->GetId(), glm::vec3(voxelX, voxelY, voxelZ), VoxelFace::TOPFACE);
            }
        }
        
        //if its above zero
        if(voxelY > 0){
            unsigned int blockBelow = voxelX + width * (voxelZ + width * (voxelY - 1));
            if(VoxelStorage::GetVoxel(voxels[blockBelow])->GetType() == VoxelType::AIRVOXEL 
            || VoxelStorage::GetVoxel(voxels[blockBelow])->GetType() == VoxelType::FOLIAGEVOXEL){
                BuildMesh(blockMesh, currentVoxel->GetId(), glm::vec3(voxelX, voxelY, voxelZ), VoxelFace::BOTTOMFACE);
            }
        }

        //left and right Front and Back need to check if its on the edge and if its on the edge get the neighbour chunk and see if that block is solid
        
        //This generates a righht face for all blocks that are not an edge so checks the blocks inside the voxelGrid
        if(voxelX < width - 1){
            unsigned int blockRight = (voxelX + 1) + width * (voxelZ + width * voxelY);
            if(VoxelStorage::GetVoxel(voxels[blockRight])->GetType() == VoxelType::AIRVOXEL 
            || VoxelStorage::GetVoxel(voxels[blockRight])->GetType() == VoxelType::FOLIAGEVOXEL){
                BuildMesh(blockMesh, currentVoxel->GetId(), glm::vec3(voxelX, voxelY, voxelZ), VoxelFace::RIGHTFACE);
            }
        }
        else{
            VoxelGrid* neighbourChunk = WorldGeneratorRework::GetChunk(worldPosition + glm::vec3(width, 0, 0));
            //Need to get the block on the very edge
            unsigned int neighbourBlock = 0 + width * (voxelZ + width * voxelY);
            if(VoxelStorage::GetVoxel(neighbourChunk->GetVoxels()[neighbourBlock])->GetType() == VoxelType::AIRVOXEL 
            || VoxelStorage::GetVoxel(voxels[neighbourBlock])->GetType() == VoxelType::FOLIAGEVOXEL){
                BuildMesh(blockMesh, currentVoxel->GetId(), glm::vec3(voxelX, voxelY, voxelZ), VoxelFace::RIGHTFACE);
            }
        }

        //This generates a left face for all blocks that are not an edge so checks the blocks inside the voxelGrid
        if(voxelX > 0){
            unsigned int blockLeft = (voxelX - 1) + width * (voxelZ + width * voxelY);
            if(VoxelStorage::GetVoxel(voxels[blockLeft])->GetType() == VoxelType::AIRVOXEL 
            || VoxelStorage::GetVoxel(voxels[blockLeft])->GetType() == VoxelType::FOLIAGEVOXEL){
                BuildMesh(blockMesh, currentVoxel->GetId(), glm::vec3(voxelX, voxelY, voxelZ), VoxelFace::LEFTFACE);
            }
        }
        else{
            VoxelGrid* neighbourChunk = WorldGeneratorRework::GetChunk(glm::vec3(worldPosition.x, worldPosition.y, worldPosition.z) - glm::vec3(width, 0, 0));
            //Need to get the block on the very edge
            unsigned int neighbourBlock = depth + width * (voxelZ + width * voxelY);
            if(VoxelStorage::GetVoxel(neighbourChunk->GetVoxels()[neighbourBlock])->GetType() == VoxelType::AIRVOXEL 
            || VoxelStorage::GetVoxel(voxels[neighbourBlock])->GetType() == VoxelType::FOLIAGEVOXEL){
                BuildMesh(blockMesh, currentVoxel->GetId(), glm::vec3(voxelX, voxelY, voxelZ), VoxelFace::LEFTFACE);
            }  
        }

        //Now generate faces for front and back for all faces inside the grid
        if(voxelZ < depth - 1){
            unsigned int blockFront = voxelX + width * ((voxelZ + 1) + width * voxelY);
            if(VoxelStorage::GetVoxel(voxels[blockFront])->GetType() == VoxelType::AIRVOXEL 
            || VoxelStorage::GetVoxel(voxels[blockFront])->GetType() == VoxelType::FOLIAGEVOXEL){
                BuildMesh(blockMesh, currentVoxel->GetId(), glm::vec3(voxelX, voxelY, voxelZ), VoxelFace::FRONTFACE);
            }
        }
        else{
            VoxelGrid* neighbourChunk = WorldGeneratorRework::GetChunk(worldPosition + glm::vec3(0, 0, depth));
            //Need to get the block on the very edge
            unsigned int neighbourBlock = voxelX + width * (depth + width * voxelY);
            if(VoxelStorage::GetVoxel(neighbourChunk->GetVoxels()[neighbourBlock])->GetType() == VoxelType::AIRVOXEL 
            || VoxelStorage::GetVoxel(voxels[neighbourBlock])->GetType() == VoxelType::FOLIAGEVOXEL){
                BuildMesh(blockMesh, currentVoxel->GetId(), glm::vec3(voxelX, voxelY, voxelZ), VoxelFace::FRONTFACE);
            }
        }

        if(voxelZ > 0){
            unsigned int blockBack = voxelX + width * ((voxelZ - 1) + width * voxelY);
            if(VoxelStorage::GetVoxel(voxels[blockBack])->GetType() == VoxelType::AIRVOXEL 
            || VoxelStorage::GetVoxel(voxels[blockBack])->GetType() == VoxelType::FOLIAGEVOXEL){
                BuildMesh(blockMesh, currentVoxel->GetId(), glm::vec3(voxelX, voxelY, voxelZ), VoxelFace::BACKFACE);
            }
        }
        else{
            //need to get the neighbour chunk and check if the block in that chunk is air
            VoxelGrid* neighbourChunk = WorldGeneratorRework::GetChunk(worldPosition - glm::vec3(0, 0, depth));
            //Need to get the block on the very edge
            unsigned int neighbourBlock = voxelX + width * (0 + width * voxelY);
            if(VoxelStorage::GetVoxel(neighbourChunk->GetVoxels()[neighbourBlock])->GetType() == VoxelType::AIRVOXEL 
            || VoxelStorage::GetVoxel(voxels[neighbourBlock])->GetType() == VoxelType::FOLIAGEVOXEL){
                BuildMesh(blockMesh, currentVoxel->GetId(), glm::vec3(voxelX, voxelY, voxelZ), VoxelFace::BACKFACE);
            }
        }
    }

    needUpdate = false;
}

void VoxelGrid::BuildMesh(BlockMesh* mesh, unsigned int currentBlock, glm::vec3 blockPos, VoxelFace currentFace){
    std::vector<float> vertices = mesh->GetVertices();
    std::vector<unsigned int> faceIndices = mesh->GetFaceIndices(currentFace);
    terrainMesh.SetTexture(TextureAtlasStorage::GetTexture("BaseAtlas"));
    //loop through each face and build the model
    glm::vec4 textureUVs = 
    TextureAtlasStorage::GetTexture("BaseAtlas")->GetUV(VoxelStorage::GetVoxel(currentBlock)->GetTextureId(currentFace));
    unsigned int baseVertex = terrainMesh.GetVertices().size() / 8;
    //Need to loop over the indices in this case top face indices
    //Then need to add the vertices to the mesh with the position offset
    for(int faceIndex = 0; faceIndex < 6; faceIndex++){
        terrainMesh.GetVertices().push_back(vertices[faceIndices[faceIndex] * 8] + blockPos.x);
        terrainMesh.GetVertices().push_back(vertices[faceIndices[faceIndex] * 8 + 1] + blockPos.y);
        terrainMesh.GetVertices().push_back(vertices[faceIndices[faceIndex] * 8 + 2] + blockPos.z);

        float uvX = vertices[faceIndices[faceIndex] * 8 + 3];
        float uvY = vertices[faceIndices[faceIndex] * 8 + 4];

        terrainMesh.GetVertices().push_back(glm::mix(textureUVs.x, textureUVs.z, uvX)); 
        terrainMesh.GetVertices().push_back(glm::mix(textureUVs.y, textureUVs.w, uvY));
        // mesh.GetVertices().push_back(vertices[faceIndices[faceIndex] * 8 + 3]);
        // mesh.GetVertices().push_back(vertices[faceIndices[faceIndex] * 8 + 4]);
        

        terrainMesh.GetVertices().push_back(vertices[faceIndices[faceIndex] * 8 + 5]);
        terrainMesh.GetVertices().push_back(vertices[faceIndices[faceIndex] * 8 + 6]);
        terrainMesh.GetVertices().push_back(vertices[faceIndices[faceIndex] * 8 + 7]);
    }

    for(int i = 0; i < 6; i++){
        terrainMesh.GetIndices().push_back(baseVertex + i);
    }
}

void VoxelGrid::SetWorldPosition(glm::vec3 worldPosition){
    this->worldPosition = worldPosition;
}

void VoxelGrid::SetNeedUpdate(bool needUpdate){
    this->needUpdate = needUpdate;
}

Mesh* VoxelGrid::GetTerrainMesh(){
    return &terrainMesh;
}

glm::vec3 VoxelGrid::GetWorldPosition(){
    return worldPosition;
}

bool VoxelGrid::GetNeedUpdate(){
    return needUpdate;
}

std::vector<std::uint32_t>& VoxelGrid::GetVoxels(){
    return voxels;
}

unsigned int VoxelGrid::GetWidth(){
    return width;   
}

unsigned int VoxelGrid::GetHeight(){
    return height;   
}

unsigned int VoxelGrid::GetDepth(){
    return depth;   
}






