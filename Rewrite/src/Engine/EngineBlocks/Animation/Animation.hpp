#pragma once
#include <iostream>
#include <unordered_map>
#include <BoneTrack.hpp>

class Animation{
    public:
        Animation();
        void SetName(std::string name);
        void SetDuration(float duration);
        void SetTicksPerSecond(float ticksPerSecond);
        void AddBoneTrack(std::string boneName);

        std::string GetName();
        float GetDuration();
        float GetTicksPerSecond();
        BoneTrack* GetBoneTrack(std::string boneName);
    private:
        std::string name;
        float duration;
        float ticksPerSecond;
        //They key is the bone name which represents all the keyframe data for that bone
        std::unordered_map<std::string, BoneTrack> keyFrames;
};