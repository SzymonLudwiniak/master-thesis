#include "configuration/configuration.hpp"
#ifndef __glad_h_
#include <glad/glad.h>
#endif
#include <iostream>

#include "shader/deferred_renderer/deferred_renderer.hpp"
#include "utility/benchmarker/shader_benchmarker.hpp"

namespace mgr {
DeferredRenderer::DeferredRenderer(unsigned int viewportWidth,
                                   unsigned int viewportHeight)
    : _geometryPass("../inc/core/shader/glsl/deferred_pipeline/geometry_shader/"
                    "geometry_shader.vs",
                    "../inc/core/shader/glsl/deferred_pipeline/geometry_shader/"
                    "geometry_shader.fs"),
      _lightingPass("../inc/core/shader/glsl/deferred_pipeline/deferred_shader/"
                    "deferred_shader.vs",
                    "../inc/core/shader/glsl/deferred_pipeline/deferred_shader/"
                    "deferred_shader.fs"),
      _lightingPassNoCluster(
          "../inc/core/shader/glsl/deferred_pipeline/deferred_shader/"
          "deferred_shader.vs",
          "../inc/core/shader/glsl/deferred_pipeline/deferred_shader/"
          "deferred_shader_no_cluster.fs"),
      _viewportSize(viewportWidth, viewportHeight) {

    // clang-format off
    float vertices[] = {
        // positions        // texture Coords
        -1.0f, +1.0f,  0.0f,  0.0f,  1.0f,
        -1.0f, -1.0f,  0.0f,  0.0f,  0.0f,
       +1.0f,+1.0f, 0.0f, 1.0f, 1.0f,
       +1.0f,-1.0f, 0.0f, 1.0f, 0.0f,
    };
    // clang-format on
    glGenVertexArrays(1, &_VAO);
    glGenBuffers(1, &_VBO);
    glBindVertexArray(_VAO);
    glBindBuffer(GL_ARRAY_BUFFER, _VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), &vertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float),
                          (void *)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float),
                          (void *)(3 * sizeof(float)));

    glGenFramebuffers(1, &_defferedRenderer);
    glBindFramebuffer(GL_FRAMEBUFFER, _defferedRenderer);

    // position color buffer
    glGenTextures(1, &_gPosition);
    glBindTexture(GL_TEXTURE_2D, _gPosition);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, _viewportSize.x, _viewportSize.y,
                 0, GL_RGBA, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D,
                           _gPosition, 0);

    // normal color buffer
    glGenTextures(1, &_gNormal);
    glBindTexture(GL_TEXTURE_2D, _gNormal);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, _viewportSize.x, _viewportSize.y,
                 0, GL_RGBA, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D,
                           _gNormal, 0);

    // color + specular color buffer
    glGenTextures(1, &_gAlbedoSpec);
    glBindTexture(GL_TEXTURE_2D, _gAlbedoSpec);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, _viewportSize.x, _viewportSize.y, 0,
                 GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT2, GL_TEXTURE_2D,
                           _gAlbedoSpec, 0);

    _attachments[0] = GL_COLOR_ATTACHMENT0;
    _attachments[1] = GL_COLOR_ATTACHMENT1;
    _attachments[2] = GL_COLOR_ATTACHMENT2;
    glDrawBuffers(3, _attachments);

    glGenRenderbuffers(1, &_rboDepth);
    glBindRenderbuffer(GL_RENDERBUFFER, _rboDepth);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, viewportWidth,
                          viewportHeight);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT,
                              GL_RENDERBUFFER, _rboDepth);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        std::cout << "[DeferredRenderer]Framebuffer is not complete!!!"
                  << std::endl;
    }
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    _lightingPass.use();
    _lightingPass.setInt("gPosition", 0);
    _lightingPass.setInt("gNormal", 1);
    _lightingPass.setInt("gAlbedoSpec", 2);

    _lightingPassNoCluster.use();
    _lightingPassNoCluster.setInt("gPosition", 0);
    _lightingPassNoCluster.setInt("gNormal", 1);
    _lightingPassNoCluster.setInt("gAlbedoSpec", 2);
}

DeferredRenderer::~DeferredRenderer() {
    glDeleteTextures(1, &_gPosition);
    glDeleteTextures(1, &_gNormal);
    glDeleteTextures(1, &_gAlbedoSpec);
    glDeleteFramebuffers(1, &_defferedRenderer);
    glDeleteRenderbuffers(1, &_rboDepth);
    glDeleteBuffers(1, &_VBO);
    glDeleteVertexArrays(1, &_VAO);
}

Shader &DeferredRenderer::getGeometryShader() { return _geometryPass; }

Shader &DeferredRenderer::getLightingShader() {
    if (Configuration::pipeline != Configuration::Pipeline::BRUTE_FORCE) {
        return _lightingPass;
    }
    return _lightingPassNoCluster;
}

void DeferredRenderer::setGeometryMatrices(glm::mat4 &projection,
                                           glm::mat4 &view, glm::mat4 &model) {
    glBindFramebuffer(GL_FRAMEBUFFER, _defferedRenderer);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    _geometryPass.use();
    _geometryPass.setMat4("projection", projection);
    _geometryPass.setMat4("view", view);
    _geometryPass.setMat4("model", model);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void DeferredRenderer::renderGeometry(Model &model) {
    glBindFramebuffer(GL_FRAMEBUFFER, _defferedRenderer);
    model.draw(_geometryPass);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void DeferredRenderer::renderGeometry(Mesh &mesh) {
    glBindFramebuffer(GL_FRAMEBUFFER, _defferedRenderer);
    mesh.draw(_geometryPass);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void DeferredRenderer::renderLight() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    if (Configuration::pipeline != Configuration::Pipeline::BRUTE_FORCE) {
        _lightingPass.use();
    } else {
        _lightingPassNoCluster.use();
    }
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, _gPosition);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, _gNormal);
    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_2D, _gAlbedoSpec);
}

void DeferredRenderer::copyGeometryDepthToDefaultFramebuffer() {
    glBindFramebuffer(GL_READ_FRAMEBUFFER, _defferedRenderer);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
    glBlitFramebuffer(0, 0, _viewportSize.x, _viewportSize.y, 0, 0,
                      _viewportSize.x, _viewportSize.y, GL_DEPTH_BUFFER_BIT,
                      GL_NEAREST);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void DeferredRenderer::draw() {
    glBindVertexArray(_VAO);
    auto key = ShaderBenchmarker::startMeasure("DEFERRED_RENDER");
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    ShaderBenchmarker::stopMeasure(key);
    glBindVertexArray(0);
}
} // namespace mgr