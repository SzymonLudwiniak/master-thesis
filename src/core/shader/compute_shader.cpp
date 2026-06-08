#include "shader/compute_shader.hpp"

#ifndef __glad_h_
#include <glad/glad.h>
#endif

#include <fstream>
#include <iostream>
#include <sstream>

namespace mgr {
ComputeShader::ComputeShader(const std::string &computePath) {
    std::string computeCode;
    std::ifstream cShaderFile;

    cShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    try {
        cShaderFile.open(computePath);
        std::stringstream cShaderStream;

        cShaderStream << cShaderFile.rdbuf();

        cShaderFile.close();

        computeCode = cShaderStream.str();
    } catch (std::ifstream::failure &e) {
        std::cerr << "ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ: " << e.what()
                  << std::endl;
    }
    const char *cShaderCode = computeCode.c_str();
    unsigned int compute;

    compute = glCreateShader(GL_COMPUTE_SHADER);
    glShaderSource(compute, 1, &cShaderCode, NULL);
    glCompileShader(compute);
    checkCompileErrors(compute, "COMPUTE");

    _ID = glCreateProgram();
    glAttachShader(_ID, compute);
    glLinkProgram(_ID);
    checkCompileErrors(_ID, "PROGRAM");

    glDeleteShader(compute);
}
} // namespace mgr