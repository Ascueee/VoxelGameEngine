#pragma once
#include <Light.hpp>

class DirectionalLight : public Light{
    public:
        DirectionalLight();
        void SetAmbient(glm::vec3 ambient);
        void SetSpecular(glm::vec3 specular);

        glm::vec3 GetAmbient();
        glm::vec3 GetSpecular();
    private:
        glm::vec3 ambient;
        glm::vec3 specular;
};