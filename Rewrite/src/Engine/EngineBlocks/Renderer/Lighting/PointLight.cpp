#include <PointLight.hpp>

PointLight::PointLight(){}


void PointLight::SetAmbient(glm::vec3 ambient){
    this->ambient = ambient;
}

void PointLight::SetSpecular(glm::vec3 specular){
    this->specular = specular;
}

void PointLight::SetConstant(float constant){
    this->constant = constant;
}
void PointLight::SetLinear(float linear){
    this->linear = linear;
}
void PointLight::SetQuadratic(float quadratic){
    this->quadratic = quadratic;
}

glm::vec3 PointLight::GetAmbient(){
    return ambient;
}

glm::vec3 PointLight::GetSpecular(){
    return specular;
}

float PointLight::GetConstant(){
    return constant;
}

float PointLight::GetLinear(){
    return linear;
}

float PointLight::GetQuadratic(){
    return quadratic;
}
