#include <AnimationStorage.hpp>

std::unordered_map<std::string, Animation> AnimationStorage::animations;
AnimationStorage::AnimationStorage(){}

void AnimationStorage::Load(){
    std::string folderPath = "/Users/hayyan/Desktop/Repos/CPPEngine/Rewrite/src/Assets/Animations";
    Assimp::Importer animationImporter;

    for (const auto& entry : std::filesystem::directory_iterator(folderPath)){

        if(!entry.is_regular_file()){
            continue;
        }    
        std::string extension = entry.path().extension().string();

        if (extension != ".fbx"){
            std::cout << "[Animaton Storage] Im Failing here \n";
            std::cout << "[Animation Storage] skipping file not obj or fbx\n";
            continue;
        }

        const aiScene* scene = animationImporter.ReadFile(entry.path().string(), 0);

        if(!scene || !scene->mRootNode){
            std::cout << "[Animation Storage] {" << animationImporter.GetErrorString() << "} \n";
            continue;
        }

        std::string animationName = entry.path().stem().string();
        Animation animation;
        animation.SetName(animationName);

        animations.emplace(animationName, animation);
        std::cout << "-------------------------- \n";
        std::cout << "[Animation Storage] Loading Animation {" << animationName << "} \n";

        ProcessAnimations(scene, animation.GetName());
    }
}


void AnimationStorage::ProcessAnimations(const aiScene* scene, std::string animationName){

    Animation& currentAnimation = animations[animationName];

    for(unsigned int i = 0; i < scene->mNumAnimations; i++){
        aiAnimation* a = scene->mAnimations[i];
        std::cout << "[Animation Storage] anim " << i << " name {" << a->mName.C_Str()
                  << "} duration=" << a->mDuration << " tps=" << a->mTicksPerSecond
                  << " channels=" << a->mNumChannels << "\n";
    }

    //Each node represents a bone
    for(int i = 0; i < scene->mNumAnimations; i++){
        aiAnimation* assimpAnimation = scene->mAnimations[i];
        currentAnimation.SetTicksPerSecond(assimpAnimation->mTicksPerSecond);
        currentAnimation.SetDuration(assimpAnimation->mDuration);

        // each channel (not each node) is one bone's keyframes
        for(int c = 0; c < assimpAnimation->mNumChannels; c++){
            aiNodeAnim* channel = assimpAnimation->mChannels[c];
            std::string boneName = channel->mNodeName.C_Str();

            std::cout << "[Animation Storage]   channel {" << assimpAnimation->mChannels[c]->mNodeName.C_Str() << "}\n";

            if(currentAnimation.GetBoneTrack(boneName) == nullptr){
                currentAnimation.AddBoneTrack(boneName);
            }

            //Retirves boneTrack which stores keyframes
            //Stores all the keyframes by bone
            BoneTrack* BoneTrack = currentAnimation.GetBoneTrack(boneName);

            std::cout << "[Animation Storage] Extracing Animation on bone {" << boneName << "} \n";

            for(int p = 0; p < channel->mNumPositionKeys; p++){
                VectorKeyFrame positionKeyFrame;
                positionKeyFrame.time = channel->mPositionKeys[p].mTime;

                float x = channel->mPositionKeys[p].mValue.x;
                float y = channel->mPositionKeys[p].mValue.y;
                float z = channel->mPositionKeys[p].mValue.z;
                positionKeyFrame.position = glm::vec3(x, y, z);

                BoneTrack->positionKeys.push_back(positionKeyFrame);
            }

            for(int r = 0; r < channel->mNumRotationKeys; r++){
                QuaternionKeyFrame rotationKeyFrame;
                rotationKeyFrame.time = channel->mRotationKeys[r].mTime;

                float w = channel->mRotationKeys[r].mValue.w;
                float x = channel->mRotationKeys[r].mValue.x;
                float y = channel->mRotationKeys[r].mValue.y;
                float z = channel->mRotationKeys[r].mValue.z;
                rotationKeyFrame.rotation = glm::quat(w, x, y, z);

                BoneTrack->rotationKeys.push_back(rotationKeyFrame);
            }

            for(int s = 0; s < channel->mNumScalingKeys; s++){
                VectorKeyFrame scaleKeyFrame;
                scaleKeyFrame.time = channel->mScalingKeys[s].mTime;

                float x = channel->mScalingKeys[s].mValue.x;
                float y = channel->mScalingKeys[s].mValue.y;
                float z = channel->mScalingKeys[s].mValue.z;
                scaleKeyFrame.position = glm::vec3(x, y, z);

                BoneTrack->scaleKeys.push_back(scaleKeyFrame);
            }
        }
    }
}

Animation* AnimationStorage::GetAnimation(std::string animationName){
    if(animations.find(animationName) == animations.end()){
        std::cout << "[Animation Storage] ERROR: Animation Not Found \n";
        return nullptr;
    }
    else{
        return &animations[animationName];
    }
}