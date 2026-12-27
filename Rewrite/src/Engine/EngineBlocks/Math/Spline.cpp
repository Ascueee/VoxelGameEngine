#include <Spline.hpp>

Spline::Spline(){}

glm::vec2 Spline::CubicSpline(std::vector<glm::vec2> controlPoints, float time){
    float t2 = time * time;
    float t3 = t2 * time;

    float mt = 1.0f - time;
    float mt2 = mt * mt;
    float mt3 = mt2 * mt;

    return controlPoints[0] * mt3 + 3.0f * controlPoints[1] * mt2 * time + 3.0f * controlPoints[2] * mt * t2 + controlPoints[3] * t3;
}

glm::vec2 Spline::QuinticSpline(std::vector<glm::vec2> controlPoints, float time){
    float t2 = time * time;
    float t3 = t2 * time;
    float t4 = t3 * time;
    float t5 = t4 * time;

    float mt = 1.0f - time;
    float mt2 = mt * mt;
    float mt3 = mt2 * mt;
    float mt4 = mt3 * mt;
    float mt5 = mt4 * mt;

    return controlPoints[0] * mt5 + 5.0f * controlPoints[1] * mt4 * time + 10.0f * controlPoints[2] * mt3 * t2
         + 10.0f * controlPoints[3] * mt2 * t3 + 5.0f * controlPoints[4] * mt * t4 + controlPoints[5] * t5;
}