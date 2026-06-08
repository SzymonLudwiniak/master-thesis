#pragma once

#include <glm/glm.hpp>

#include "shader/shader.hpp"
#include "structures/light.hpp"

namespace mgr {
class LightSource {
  public:
    LightSource(const LightAttributes &attributes);

    void draw(Shader &shader);

    void setPosition(const glm::vec3 &position);
    glm::vec3 getPosition();

    void setColor(const glm::vec3 &color);
    glm::vec3 getColor();

    LightAttributes getAttributes();

  private:
    LightAttributes _lightAttributes;

    unsigned int _VAO;
};
} // namespace mgr