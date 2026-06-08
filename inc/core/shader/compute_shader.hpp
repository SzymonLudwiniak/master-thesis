#pragma once

#include "i_shader/i_shader.hpp"
#include <string>

namespace mgr {
class ComputeShader : public IShader {
  public:
    ComputeShader(const std::string &computePath);
};
} // namespace mgr