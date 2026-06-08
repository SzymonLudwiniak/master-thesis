#pragma once

#include <vector>

#include "core/shader/shader.hpp"
#include "ui/structures/point.hpp"

namespace mgr {
class CenterCross {
  public:
    CenterCross();
    void draw(Shader &shader);

  private:
    unsigned int _VAO;
    unsigned int _VBO;

    std::vector<Point> _points;
};
} // namespace mgr