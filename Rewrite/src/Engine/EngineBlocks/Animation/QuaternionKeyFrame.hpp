#pragma once
#include <iostream>
#include <glm/gtc/quaternion.hpp>

class QuaternionKeyFrame{
    public:
        float time;
        glm::quat rotation;
};