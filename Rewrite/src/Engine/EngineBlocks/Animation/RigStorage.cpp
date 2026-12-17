#include <RigStorage.hpp>

std::unordered_map<std::string, Rig> RigStorage::rigs;
RigStorage::RigStorage(){}

//This will go through each file in the rig assets folder and load the heirarchy of the bones
void RigStorage::Load(){
    std::string folderPath = "/Users/hayyan/Desktop/Repos/CPPEngine/Rewrite/src/Assets/Rigs";
    Assimp::Importer rigImporter;

    for (const auto& entry : std::filesystem::directory_iterator(folderPath)){

        if(!entry.is_regular_file()){
            continue;
        }    
        std::string extension = entry.path().extension().string();

        if (extension != ".obj" && extension != ".fbx"){
            std::cout << "[Rig Storage] Im Failing here \n";
            std::cout << "[Rig Storage] skipping file not obj or fbx\n";
            continue;
        }

        const aiScene* scene = rigImporter.ReadFile(entry.path().string(), 0);

        if(!scene || !scene->mRootNode){
            std::cout << "[Rig Storage] FAILED TO LOAD RIG : {" << rigImporter.GetErrorString() << "} \n";
            continue;
        }

        Rig rig;
        std::string rigName = entry.path().stem().string();
        rig.SetName(rigName);
        rigs.emplace(rigName, rig);

        std::cout << "-------------------------- \n";
        std::cout << "[Rig Storage] Loading Rig{" << rigName << "} \n";


        ProcessNode(scene->mRootNode, scene, rigName, 0);
    }

    std::cout << "-------------------------- \n";
}

//Creates the heirarchy of the bones which is saved for entities to use for their animation skeleton
void RigStorage::ProcessNode(aiNode* node, const aiScene* scene, std::string rigName, int depth){
    Rig& rig = rigs[rigName];
    //The bone does not exist create a bone
    Bone bone;
    bone.localTransform = glm::transpose(glm::make_mat4(&node->mTransformation.a1));

    if (depth == 0) {
        rig.SetRootName(node->mName.C_Str());
        
        glm::mat4 rootTransform = glm::transpose(glm::make_mat4(&node->mTransformation.a1));
        rig.SetInverseRootTransform(glm::inverse(rootTransform));
    }

    for(int i = 0; i < node->mNumChildren; i++){
        bone.children.push_back(node->mChildren[i]->mName.C_Str());
    }

    rig.AddBone(bone, node->mName.C_Str());

    //Each node represents a bone
    std::cout << "[Rig Storage] " << std::string(depth * 2, ' ') << bone.name << " | " << bone.id << "\n";
    for(int i = 0; i < node->mNumChildren; i++){
        ProcessNode(node->mChildren[i], scene, rigName, depth + 1);
    }
}

Rig* RigStorage::GetRig(std::string rigName){
    if(rigs.find(rigName) == rigs.end()){
        std::cout << "[Rig Storage] ERROR:: Cant Find Rig \n";
        return nullptr;
    }
    else{
        return &rigs.at(rigName);
    }
}