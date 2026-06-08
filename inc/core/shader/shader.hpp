#pragma once

#include "i_shader/i_shader.hpp"
#include <string>

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace mgr {
class Shader : public IShader {
  public:
    Shader(const std::string &vertexPath, const std::string &fragmentPath);

    Shader(const std::string &vertexPath, const std::string &geometryPath,
           const std::string &fragmentPath);
};
} // namespace mgr