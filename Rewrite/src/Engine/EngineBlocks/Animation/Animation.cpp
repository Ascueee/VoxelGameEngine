#include <Animation.hpp>

Animation::Animation(){}

void Animation::SetName(std::string name){
    this->name = name;
}

void Animation::SetDuration(float duration){
    this->duration = duration;
}

void Animation::SetTicksPerSecond(float ticksPerSecond){
    this->ticksPerSecond = ticksPerSecond;
}

void Animation::AddBoneTrack(std::string boneName){
    BoneTrack newBone;

    keyFrames.emplace(boneName, newBone);
}

std::string Animation::GetName(){
    return name;
}

float Animation::GetDuration(){
    return duration;
}

float Animation::GetTicksPerSecond(){
    return ticksPerSecond;
}

BoneTrack* Animation::GetBoneTrack(std::string boneName){

    if(keyFrames.find(boneName) == keyFrames.end()){
        return nullptr;
    }
    else{
        return &keyFrames[boneName];
    }
}