#include <DirectionalLight.hpp>


DirectionalLight::DirectionalLight(){}

void DirectionalLight::SetAmbient(glm::vec3 ambient){
    this->ambient = ambient;
}

void DirectionalLight::SetSpecular(glm::vec3 specular){
    this->specular = specular;
}

glm::vec3 DirectionalLight::GetAmbient(){
    return ambient;
}

glm::vec3 DirectionalLight::GetSpecular(){
    return specular;
}

