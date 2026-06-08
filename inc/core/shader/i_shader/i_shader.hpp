#pragma once

#include <array>
#include <string>

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace mgr {
class IShader {
  public:
    void use();

    unsigned int getID();

    void setBool(const std::string &name, bool value) const;
    void setInt(const std::string &name, int value) const;
    void setFloat(const std::string &name, float value) const;
    void setVec2f(const std::string &name, std::array<float, 2> &value) const;
    void setVec2f(const std::string &name, const glm::vec2 &value) const;
    void setVec3f(const std::string &name, const glm::vec3 &value) const;
    void setUVec3(const std::string &name, const glm::uvec3 &value) const;
    void setVec4f(const std::string &name, const glm::vec4 &value) const;
    void setMat4(const std::string &name, glm::mat4 &transformation) const;

  protected:
    void checkCompileErrors(unsigned int shader, std::string type);

    unsigned int _ID;
};
} // namespace mgr