#include <Animator.hpp>

float Animator::deltaTime;
Animator::Animator(){}

//I need to get the rig that has the hierarchy of bones 
//Then I need to get the animation controller which has the globalBoneMatrices and FinalBoneMatrices
//The bone Id from rig should match the index for the matrices in animaton controller
//the bone also holds the localTransform needed for the animation

//Then run the animation using the settings the in the animation controller
//the animation controller controles what animation is playing the rig etc
void Animator::Animate(AnimationController* controller, std::string animationName){
    //Need to get the animation from animation storage
    Animation* currentAnimation = AnimationStorage::GetAnimation(animationName);
    Rig* currentRig = RigStorage::GetRig(controller->rigName);
    controller->currentAnimation = currentAnimation->GetName();
    controller->animationTime += deltaTime * currentAnimation->GetDuration();

    float duration = currentAnimation->GetDuration();
    if(duration > 0.0f && controller->animationTime >= duration){
        controller->animationTime = fmod(controller->animationTime, duration);
    }

    if(controller->finalBoneMatrices.empty()){
        controller->finalBoneMatrices.resize(currentRig->GetBoneCount(), glm::mat4(1.0f));
        controller->globslMatrices.resize(currentRig->GetBoneCount(), glm::mat4(1.0f));
    }

    static int frame = 0;
    if(frame++ % 60 == 0){
        std::cout << "[Anim] dt=" << deltaTime
                << " ticksPerSec=" << currentAnimation->GetTicksPerSecond()
                << " duration=" << currentAnimation->GetDuration()
                << " time=" << controller->animationTime << "\n";
    }

    //Need to move the animation time up from the currentanimation with delta time
    //using the rig need to go through the hierarchy of bones
    //from the rig need to get the bone
    //from the rig need to get the local and offset matrix
    //each animation has bonetracks which is saved per bone
    //find the current keyframe from the bonetrack
    //create the local pose matrix from the keyframe position, rotation, and scale
    //if the bone does not have a keyframe use the bone localTransform for it
    //then calculate he global matrix using parent global and localPose
    //then the final bone matrix is global matrix * rigOffSetMatrix
    RunAnimation(controller, AnimationStorage::GetAnimation(controller->currentAnimation),  glm::mat4(1.0f), currentRig->GetRoot(), currentRig->GetName(), deltaTime);
}

static void UpdateDeltaTime(float deltaTime){

}

void Animator::RunAnimation(AnimationController* controller, Animation* animation, glm::mat4 parentGlobal, Bone* bone, std::string rigName, float deltaTime){
    Rig& rig = *RigStorage::GetRig(rigName);
    //std::cout << "[Run Animation] running animation on {" << bone->name "} \n";
    BoneTrack* track = animation->GetBoneTrack(bone->name);
    glm::mat4 local;

    //Create the local matrix
    if(track == nullptr){
        local = bone->localTransform;
    }
    else{
        float time = controller->animationTime;
        local = glm::translate(glm::mat4(1.0f), track->GetPosition(time)) * glm::mat4_cast(track->GetRotation(time)) * glm::scale(glm::mat4(1.0f), track->GetScale(time));
        
        // // float time = 0.0f;                                  
        // // local = glm::translate(glm::mat4(1.0f), track->GetPosition(time))
        // //     * glm::mat4_cast(track->GetRotation(time))
        // //     * glm::scale(glm::mat4(1.0f), track->GetScale(time));
    }


    //Create the global patrix using the parent global aswell
    //Need to save parent global
    glm::mat4 global = parentGlobal * local;
    controller->globslMatrices[bone->id] = global;

    //Then need to create finalBoneMatrix which is finalBoneMatrix = globalMatrix * boneOffSet
    //Then need to save parent global
    glm::mat4 finalBoneMatrix = rig.GetInverseRootTransform() * global * bone->offSetMatrix;

    controller->finalBoneMatrices[bone->id] = finalBoneMatrix;

    //Itterate through the children of the bone
    for(int i = 0; i < bone->children.size(); i++){
        RunAnimation(controller, AnimationStorage::GetAnimation(controller->currentAnimation), controller->globslMatrices[bone->id], rig.GetBone(bone->children[i]), rigName, deltaTime);
    }
}

void Animator::UpdateDeltaTime(float deltaTime){
    Animator::deltaTime = deltaTime;
}

