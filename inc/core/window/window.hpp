#pragma once

#include <string>
#include <memory>
#include <optional>
#ifndef __glad_h_
#include <glad/glad.h>
#endif
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

namespace mgr {
class Window {
  public:
    static std::optional<Window> create(int width, int height,
                                        std::string title);
    GLFWwindow *getGLFWwindow() const;
    void pollEvents() const;

    void clear(float r, float g, float b, float a) const;
    void swapBuffers() const;

    bool shouldClose() const;

    void setViewport(int width, int height);
    glm::ivec2 getWindowSize();
    glm::ivec2 getFramebufferSize();

  private:
    Window(std::shared_ptr<GLFWwindow> win);

    static void frameBufferSizeCb(GLFWwindow *win, int width, int heght);

    std::shared_ptr<GLFWwindow> _win;
    glm::ivec2 _windowSize;
};
} // namespace mgr