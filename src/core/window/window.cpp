#include "window/window.hpp"
#include <GLFW/glfw3.h>

#include <glm/ext/matrix_clip_space.hpp>

#include "configuration/configuration.hpp"

namespace mgr {
std::optional<Window> Window::create(int width, int height, std::string title) {
    auto raw = glfwCreateWindow(width, height, title.c_str(), NULL, NULL);
    if (!raw) {
        return std::nullopt;
    }
    glfwMakeContextCurrent(raw);

    glfwSetFramebufferSizeCallback(raw, Window::frameBufferSizeCb);
    return Window(std::shared_ptr<GLFWwindow>(raw, glfwDestroyWindow));
}

Window::Window(std::shared_ptr<GLFWwindow> win) : _win(std::move(win)) {
    glfwGetWindowSize(_win.get(), &_windowSize.x, &_windowSize.y);
}

GLFWwindow *Window::getGLFWwindow() const { return _win.get(); }

void Window::pollEvents() const { glfwPollEvents(); }

void Window::clear(float r, float g, float b, float a) const {
    glClearColor(r, g, b, a);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Window::swapBuffers() const { glfwSwapBuffers(_win.get()); }

bool Window::shouldClose() const { return glfwWindowShouldClose(_win.get()); }

void Window::setViewport(int width, int height) {
    glViewport(0, 0, width, height);
}

glm::ivec2 Window::getWindowSize() {
    glfwGetWindowSize(_win.get(), &_windowSize.x, &_windowSize.y);
    return _windowSize;
}

glm::ivec2 Window::getFramebufferSize() {
    int width, height;
    glfwGetFramebufferSize(_win.get(), &width, &height);
    return {width, height};
}

void Window::frameBufferSizeCb(GLFWwindow *win, int width, int height) {
    glViewport(0, 0, width, height);

    Configuration::projection =
        glm::perspective(glm::radians(45.0f), float(width) / height,
                         Configuration::zNear, Configuration::zFar);
}
} // namespace mgr