#pragma once
#include <glm/glm.hpp>

namespace mgr {
struct alignas(16) VPL {
    glm::vec4 positionAndRadius;
    glm::vec4 colorAndIntensity;
};
} // namespace mgr
