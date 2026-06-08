#include "shader/i_shader/i_shader.hpp"

#ifndef __glad_h_
#include <glad/glad.h>
#endif

#include <iostream>

namespace mgr {
void IShader::use() { glUseProgram(_ID); }

unsigned int IShader::getID() { return _ID; }

void IShader::setBool(const std::string &name, bool value) const {
    glUniform1i(glGetUniformLocation(_ID, name.c_str()), (int)value);
}

void IShader::setInt(const std::string &name, int value) const {
    glUniform1i(glGetUniformLocation(_ID, name.c_str()), value);
}

void IShader::setFloat(const std::string &name, float value) const {
    glUniform1f(glGetUniformLocation(_ID, name.c_str()), value);
}

void IShader::setVec2f(const std::string &name,
                       std::array<float, 2> &value) const {
    glUniform2f(glGetUniformLocation(_ID, name.c_str()), value[0], value[1]);
}

void IShader::setVec2f(const std::string &name, const glm::vec2 &value) const {
    glUniform2f(glGetUniformLocation(_ID, name.c_str()), value[0], value[1]);
}

void IShader::setVec3f(const std::string &name, const glm::vec3 &value) const {
    glUniform3f(glGetUniformLocation(_ID, name.c_str()), value[0], value[1],
                value[2]);
}

void IShader::setUVec3(const std::string &name, const glm::uvec3 &value) const {
    glUniform3ui(glGetUniformLocation(_ID, name.c_str()), value[0], value[1],
                 value[2]);
}

void IShader::setVec4f(const std::string &name, const glm::vec4 &value) const {
    glUniform4f(glGetUniformLocation(_ID, name.c_str()), value[0], value[1],
                value[2], value[3]);
}

void IShader::setMat4(const std::string &name,
                      glm::mat4 &transformation) const {
    glUniformMatrix4fv(glGetUniformLocation(_ID, name.c_str()), 1, GL_FALSE,
                       glm::value_ptr(transformation));
}

void IShader::checkCompileErrors(unsigned int shader, std::string type) {
    int success;
    char infoLog[1024];
    if (type != "PROGRAM") {
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(shader, 1024, NULL, infoLog);
            std::cerr
                << "ERROR::SHADER_COMPILATION_ERROR of type: " << type << "\n"
                << infoLog
                << "\n -- "
                   "--------------------------------------------------- -- "
                << std::endl;
        }
    } else {
        glGetProgramiv(shader, GL_LINK_STATUS, &success);
        if (!success) {
            glGetProgramInfoLog(shader, 1024, NULL, infoLog);
            std::cerr
                << "ERROR::PROGRAM_LINKING_ERROR of type: " << type << "\n"
                << infoLog
                << "\n -- "
                   "--------------------------------------------------- -- "
                << std::endl;
        }
    }
}
} // namespace mgr