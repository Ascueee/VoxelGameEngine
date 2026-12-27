#pragma once
#include <iostream>
#include <vector>
#include <glm/glm.hpp>
#include <unordered_map>

class Spline{
    public:
        Spline();
        //Three control points
        glm::vec2 CubicSpline(std::vector<glm::vec2> controlPoints, float t);
        //Two ControlPoints
        glm::vec2 QuinticSpline(std::vector<glm::vec2> controlPoints, float t);

};