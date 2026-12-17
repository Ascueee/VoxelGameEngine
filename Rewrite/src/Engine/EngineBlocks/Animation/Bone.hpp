#pragma once
#include <iostream>

class Bone{
    public:
        std::string name;
        int id;
        glm::mat4 localTransform{1.0f};
        glm::mat4 offSetMatrix{1.0f};
        std::vector<std::string> children;
};