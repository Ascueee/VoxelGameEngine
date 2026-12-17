#pragma once
#include <iostream>
#include <AnimationController.hpp>
#include <ModelStorage.hpp>
#include <AnimationStorage.hpp>
#include <RigStorage.hpp>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/matrix_decompose.hpp>

class Animator{
    public:
        Animator();
        static void Animate(AnimationController* controller, std::string animationName);
        static void RunAnimation(AnimationController* controller, Animation* animation, glm::mat4 parentGlobal, Bone* bone, std::string rigName, float deltaTime);
        static void UpdateDeltaTime(float deltaTime);
    private:
        static float deltaTime;
};