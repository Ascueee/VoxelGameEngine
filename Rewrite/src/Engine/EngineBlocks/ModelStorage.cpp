#include <ModelStorage.hpp>

std::unordered_map<std::string, Model> ModelStorage::models;
ModelStorage::ModelStorage(){}

void ModelStorage::Load(){
    std::string folderPath = "/Users/hayyan/Desktop/Repos/CPPEngine/Rewrite/src/Assets/JsonFiles/Models";
    Assimp::Importer modelImporter;

    //TODO:: ADD MODEL JSON FILES TO STORE WHAT RIG IT HAS, THE PATH TO MODEL FILE ETC
    //I ALREADY ADDED JSON FILES NEED TO ADD THEM TO THIS LOADER
    std::cout << "------------------------------ \n";
    for (const auto& entry : std::filesystem::directory_iterator(folderPath)){
        std::ifstream file(entry.path());

        if(!file.is_open()){
            std::cout << "[Model Storage] Failed to open file \n";
            continue;
        }
        
        nlohmann::json data;
        file >> data;

        const aiScene* scene = modelImporter.ReadFile(data["path"].get<std::string>(),
            aiProcess_Triangulate | aiProcess_GenSmoothNormals | aiProcess_FlipUVs | aiProcess_CalcTangentSpace);
        
        if(!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode){
            std::cout << "[Model Storage] {" << modelImporter.GetErrorString() << "} \n";
            return;
        }

        std::string modelName = data["name"].get<std::string>();
        Model model;
        model.SetName(modelName);


        std::cout << "[Model Storage] Loading Model {" << modelName << "} \n";

        //The json holds which rig the model uses for its animation
        if(data.contains("Animation Settings")){
            model.SetRigName(data["Animation Settings"]["rig"].get<std::string>());
            model.SetIsAnimated(true);
            std::cout << "[ModelLoader] {" << modelName << "} is rigged to {" << data["Animation Settings"]["rig"] << "\n";
        }


        models.emplace(model.GetName(), model);

        ProcessNode(scene->mRootNode, scene, modelName);
    }

    std::cout << "------------------------------ \n";
}

//This is where the assimp node is processed
//The heirarchy is constructed from the node heirarchy
void ModelStorage::ProcessNode(aiNode *node, const aiScene *scene, std::string modelName){
    Model& model = models[modelName];

    for(int i = 0; i < node->mNumMeshes; i++){
        aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
        std::cout << "Processing Model Mesh {" << mesh->mName.C_Str() << "} \n";
        model.AddMesh(mesh->mName.C_Str(), ProcessMesh(mesh, scene, &model, mesh->mName.C_Str()));

        //Now that mesh has been processed check if it has bones and extract the weights
        if(mesh->HasBones() && model.GetIsAnimated() == true){
            //Goes through each bone the mesh has
            for(int j = 0; j < mesh->mNumBones; j++){
                aiBone* bone = mesh->mBones[j];

                //Need to get the boneID from the rig
                std::cout << "This is the rig name {" << model.GetRigName() << "} \n";
                //Then need to get the weights and add it to the vertex data
                Bone* rigBone = RigStorage::GetRig(model.GetRigName())->GetBone(bone->mName.C_Str());
                rigBone->offSetMatrix = glm::transpose(glm::make_mat4(&bone->mOffsetMatrix.a1));

                //Need to inputbone boneIds in the first available slot then need to put the weight
                //BUT NEED TO TAKE INTO ACCOUNT THE VERTEX STRIDE TO PUT IT IN THE RIGHT LOCATION
                int boneId = rigBone->id;

                //Every vertex this bone influences
                for(int w = 0; w < bone->mNumWeights; w++){
                    int boneVertexId = bone->mWeights[w].mVertexId;
                    float weight = bone->mWeights[w].mWeight;
                    int start = boneVertexId * 16;

                    //Put the bone in the first empty slot (-1)
                    for(int slot = 0; slot < 4; slot++){
                        if(model.GetMesh(mesh->mName.C_Str())->GetVertices()[start + 8 + slot] < 0){
                            model.GetMesh(mesh->mName.C_Str())->GetVertices()[start + 8 + slot] = boneId;
                            model.GetMesh(mesh->mName.C_Str())->GetVertices()[start + 12 + slot] = weight;
                            break;
                        }
                    }
                }
            }
        }

    }

    for(int i = 0; i < node->mNumChildren; i++){
        ProcessNode(node->mChildren[i], scene, modelName);
    }

    //After extracting mesh data need to check if mesh has bones
    //If it has bones go through each bone and extract vertex data

    //Need to put bone data here for animation
    //TODO::RENDERER NEEDS TO BE SPLIT FOR CHUNKS AND ENTITIES
    //Entities can be animated | Chunks cannot be animated(animated blocks will use block entities)
}

//This is where the mesh is created with the data set for the shader
Mesh ModelStorage::ProcessMesh(aiMesh* mesh, const aiScene* scene, Model* model, std::string meshName){
    Mesh& modelMesh = *model->GetMesh(meshName);

    for(int i = 0; i < mesh->mNumVertices; i++){
        //Position
        modelMesh.GetVertices().push_back(mesh->mVertices[i].x);
        modelMesh.GetVertices().push_back(mesh->mVertices[i].y);
        modelMesh.GetVertices().push_back(mesh->mVertices[i].z);

        //textures
        if(mesh->HasTextureCoords(0)){
            modelMesh.GetVertices().push_back(mesh->mTextureCoords[0][i].x);
            modelMesh.GetVertices().push_back(mesh->mTextureCoords[0][i].y);
        }
        else{
            modelMesh.GetVertices().push_back(0.0f);
            modelMesh.GetVertices().push_back(0.0f);
        }

        //normals
        if(mesh->HasNormals()){
            modelMesh.GetVertices().push_back(mesh->mNormals[i].x);
            modelMesh.GetVertices().push_back(mesh->mNormals[i].y);
            modelMesh.GetVertices().push_back(mesh->mNormals[i].z);
        }
        else{
            modelMesh.GetVertices().push_back(0.0f);
            modelMesh.GetVertices().push_back(0.0f);
            modelMesh.GetVertices().push_back(0.0f);
        }

        //Load empty rig data

        //BoneIds;
        modelMesh.GetVertices().push_back(-1);
        modelMesh.GetVertices().push_back(-1);
        modelMesh.GetVertices().push_back(-1);
        modelMesh.GetVertices().push_back(-1);

        //BoneWeights
        modelMesh.GetVertices().push_back(0.0f);
        modelMesh.GetVertices().push_back(0.0f);
        modelMesh.GetVertices().push_back(0.0f);
        modelMesh.GetVertices().push_back(0.0f);
    }

    for(int i = 0; i < mesh->mNumFaces; i++) {
        aiFace face = mesh->mFaces[i];
        // retrieve all indices of the face and store them in the indices vector
        for(int j = 0; j < face.mNumIndices; j++){
            modelMesh.GetIndices().push_back(face.mIndices[j]);        
        }
    }
    return modelMesh;
}

Model* ModelStorage::GetModel(std::string name){
    if(models.find(name) != models.end()){
        return &models.at(name);
    }
    else{
        return &models.at("Cube");
    }
}
