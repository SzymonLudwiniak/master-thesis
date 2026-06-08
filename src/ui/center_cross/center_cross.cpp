#include "center_cross/center_cross.hpp"
#include "core/window/window.hpp"

#include <GLFW/glfw3.h>

namespace mgr {
CenterCross::CenterCross() {
    _points.push_back(
        {glm::vec3(-100.0f, 0.0f, 0.0f), glm::vec3(1.0f, 0.0f, 0.0f)});
    _points.push_back(
        {glm::vec3(+100.0f, 0.0f, 0.0f), glm::vec3(1.0f, 0.0f, 0.0f)});
    _points.push_back(
        {glm::vec3(0.0f, -100.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f)});
    _points.push_back(
        {glm::vec3(0.0f, +100.0f, 0.0f), glm::vec3(1.0f, 1.0f, 0.0f)});
    _points.push_back(
        {glm::vec3(0.0f, 0.0f, -100.0f), glm::vec3(0.0f, 0.0f, 1.0f)});
    _points.push_back(
        {glm::vec3(0.0f, 0.0f, +100.0f), glm::vec3(0.0f, 0.0f, 1.0f)});

    glGenVertexArrays(1, &_VAO);
    glGenBuffers(1, &_VBO);

    glBindVertexArray(_VAO);
    glBindBuffer(GL_ARRAY_BUFFER, _VBO);

    glBufferData(GL_ARRAY_BUFFER, _points.size() * sizeof(Point), &_points[0],
                 GL_STATIC_DRAW);

    // point positions
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Point), (void *)0);

    // point colors
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Point),
                          (void *)offsetof(Point, color));

    glBindVertexArray(0);
}

void CenterCross::draw(Shader &shader) {
    shader.use();
    glBindVertexArray(_VAO);
    glDrawArrays(GL_LINES, 0, 6);
    glBindVertexArray(0);
}

} // namespace mgr