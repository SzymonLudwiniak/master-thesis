#pragma once

#include <GLFW/glfw3.h>

namespace mgr {
class MenuWindow {
  public:
    MenuWindow(GLFWwindow *window);

    void draw();
    void setFps(double deltaTime);

  private:
    double _deltaTime;
};
} // namespace mgr