#include <Light.hpp>

Light::Light(){}

void Light::SetPosition(glm::vec3 position){
    this->position = position;
}

void Light::SetColor(glm::vec3 color){
    this->color = color;
}

glm::vec3 Light::GetPosition(){
    return position;
}

glm::vec3 Light::GetColor(){
    return color;
}