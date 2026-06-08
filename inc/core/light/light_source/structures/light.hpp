#pragma once

#include <glm/fwd.hpp>
#include <glm/glm.hpp>

struct alignas(16) LightAttributes {
    glm::vec4 positionAndRadius;
    glm::vec4 colorAndIntensity;
    glm::vec4 diffuse;
    glm::vec4 specular;
};