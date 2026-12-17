#include <BoneTrack.hpp>

BoneTrack::BoneTrack(){}


glm::vec3 BoneTrack::GetPosition(float time) const {
    if (positionKeys.empty()) {
        return glm::vec3(0.0f);
    }

    if (positionKeys.size() == 1) {
        return positionKeys[0].position;
    }

    int i = GetKeyIndex(positionKeys, time);

    float t = (time - positionKeys[i].time) / (positionKeys[i + 1].time - positionKeys[i].time);

    t = glm::clamp(t, 0.0f, 1.0f);

    return glm::mix(positionKeys[i].position, positionKeys[i + 1].position, t);
}

glm::quat BoneTrack::GetRotation(float time) const {
    if (rotationKeys.empty()) {
        return glm::quat(1.0f, 0.0f, 0.0f, 0.0f);
    }

    if (rotationKeys.size() == 1) {
        return rotationKeys[0].rotation;
    }

    int i = GetKeyIndex(rotationKeys, time);

    float t = (time - rotationKeys[i].time) /
        (rotationKeys[i + 1].time - rotationKeys[i].time);

    t = glm::clamp(t, 0.0f, 1.0f);

    return glm::normalize(glm::slerp(rotationKeys[i].rotation,rotationKeys[i + 1].rotation, t));
}

glm::vec3 BoneTrack::GetScale(float time) const {
    if (scaleKeys.empty()) {
        return glm::vec3(1.0f);
    }

    if (scaleKeys.size() == 1) {
        return scaleKeys[0].position;
    }

    int i = GetKeyIndex(scaleKeys, time);

    float t = (time - scaleKeys[i].time) / (scaleKeys[i + 1].time - scaleKeys[i].time);

    t = glm::clamp(t, 0.0f, 1.0f);

    return glm::mix(scaleKeys[i].position, scaleKeys[i + 1].position, t);
}
