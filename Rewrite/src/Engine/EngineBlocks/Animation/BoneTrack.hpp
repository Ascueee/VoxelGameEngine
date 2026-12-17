#pragma once
#include <iostream>
#include <VectorKeyFrame.hpp>
#include <QuaternionKeyFrame.hpp>


class BoneTrack{
    public:
        BoneTrack();
        glm::vec3 GetPosition(float time) const;
        glm::quat GetRotation(float time) const;
        glm::vec3 GetScale(float time) const;
        glm::mat4 GetLocalMatrix(float time) const;

        
        std::vector<VectorKeyFrame> positionKeys;
        std::vector<QuaternionKeyFrame> rotationKeys;
        std::vector<VectorKeyFrame> scaleKeys;
    private:
        template<typename Key>
        static int GetKeyIndex(const std::vector<Key>& keys, float time);
};
#include <BoneTrack.tpp>