#pragma once
#include <Light.hpp>

class PointLight : public Light{
    public:
        PointLight();
        void SetAmbient(glm::vec3 ambient);
        void SetSpecular(glm::vec3 specular);
        void SetConstant(float constant);
        void SetLinear(float linear);
        void SetQuadratic(float quadratic);

        glm::vec3 GetAmbient();
        glm::vec3 GetSpecular();
        float GetConstant();
        float GetLinear();
        float GetQuadratic();
    private:
        glm::vec3 ambient;
        glm::vec3 specular;
        float constant;
        float linear;
        float quadratic;
};