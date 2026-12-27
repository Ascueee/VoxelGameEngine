#pragma once
#include <iostream>
#include <glm/glm.hpp>
#include <Package.hpp>

//Each entity has a animation controller which holds the final matrices
//each index in the matrix represents a bone in the rig
class AnimationController : public Package{
    public:
        AnimationController() = default;
        std::string currentAnimation;
        std::string rigName;
        bool playAnimation = false;
        float animationTime = 0.0f;
        float animationBlendAmount = 0.0f;
        std::vector<glm::mat4> globslMatrices;
        std::vector<glm::mat4> finalBoneMatrices;
};  