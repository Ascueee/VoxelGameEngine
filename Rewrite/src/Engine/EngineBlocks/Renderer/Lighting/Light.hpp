#pragma once
#include <iostream>
#include <glm/glm.hpp>

class Light{
    public:
        Light();
        void SetPosition(glm::vec3 position);
        void SetColor(glm::vec3 color);

        glm::vec3 GetPosition();
        glm::vec3 GetColor();
    protected:
        glm::vec3 position;
        glm::vec3 color;

};