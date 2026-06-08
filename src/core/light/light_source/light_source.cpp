#include "light/light_source/light_source.hpp"
#include "light/light_source/structures/light.hpp"

#ifndef __glad_h_
#include <glad/glad.h>
#endif
#include <GLFW/glfw3.h>

namespace mgr {
LightSource::LightSource(const LightAttributes &attributes)
    : _lightAttributes(attributes) {
    glGenVertexArrays(1, &_VAO);
}

void LightSource::draw(Shader &shader) {
    shader.use();
    shader.setVec3f("lightPosition",
                    glm::vec3(_lightAttributes.positionAndRadius));
    shader.setVec3f("lightColor",
                    glm::vec3(_lightAttributes.colorAndIntensity));
    glBindVertexArray(_VAO);
    glDrawArrays(GL_POINTS, 0, 1);
    glBindVertexArray(0);
}

void LightSource::setPosition(const glm::vec3 &position) {
    _lightAttributes.positionAndRadius.x = position.x;
    _lightAttributes.positionAndRadius.y = position.y;
    _lightAttributes.positionAndRadius.z = position.z;
}
glm::vec3 LightSource::getPosition() {

    return glm::vec3(_lightAttributes.positionAndRadius);
}

void LightSource::setColor(const glm::vec3 &colorAndIntensity) {
    _lightAttributes.colorAndIntensity.x = colorAndIntensity.x;
    _lightAttributes.colorAndIntensity.y = colorAndIntensity.y;
    _lightAttributes.colorAndIntensity.z = colorAndIntensity.z;
}
glm::vec3 LightSource::getColor() {
    return glm::vec3(_lightAttributes.colorAndIntensity);
}

LightAttributes LightSource::getAttributes() { return _lightAttributes; }

} // namespace mgr