#include "shader/compute_shader.hpp"
#include <memory>
#ifndef __glad_h_
#include <glad/glad.h>
#endif

#include <iostream>

#include "caustics/pool_geometry_proxy/pool_geometry_proxy.hpp"
#include "core/configuration/configuration.hpp"
#include <glm/gtc/matrix_transform.hpp>

namespace mgr {
PoolGeometryProxy::PoolGeometryProxy(glm::vec2 poolSize, glm::vec3 poolCenter,
                                     glm::vec2 resolution) {
    glGenFramebuffers(1, &_FBO);
    glBindFramebuffer(GL_FRAMEBUFFER, _FBO);

    glGenTextures(1, &_heightMap);
    glBindTexture(GL_TEXTURE_2D, _heightMap);

    _resolution =
        glm::ivec2(poolSize.x * resolution.x, poolSize.y * resolution.y);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_R32F, _resolution.x, _resolution.y, 0,
                 GL_RED, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D,
                           _heightMap, 0);

    glGenRenderbuffers(1, &_rboDepth);
    glBindRenderbuffer(GL_RENDERBUFFER, _rboDepth);

    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, _resolution.x,
                          _resolution.y);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT,
                              GL_RENDERBUFFER, _rboDepth);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        std::cout << "Framebuffer is not complete!!!" << std::endl;
    }
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    /////////////////////////////////////////////////////////

    Configuration::uRayCasterPosition =
        poolCenter + glm::vec3(0.0f, 10.0f, 0.0f);
    glm::vec3 cameraTarget = poolCenter;
    glm::vec3 cameraUp = glm::vec3(0.0f, 0.0f, -1.0f);

    _viewMatrix =
        glm::lookAt(Configuration::uRayCasterPosition, cameraTarget, cameraUp);
    glm::vec2 halfSize(poolSize.x * 0.5f, poolSize.y * 0.5f);

    _orthoProjection = glm::ortho(-halfSize.x, halfSize.x, halfSize.y,
                                  -halfSize.y, 0.1f, 100.0f);

    _mapOffset =
        glm::vec2(poolCenter.x - halfSize.x, poolCenter.z - halfSize.y);
    _mapSize = poolSize;
    std::cout << "xyz: " << Configuration::uRayCasterPosition.x << " "
              << Configuration::uRayCasterPosition.y << " "
              << Configuration::uRayCasterPosition.z << "\n";

    _shader = std::make_unique<Shader>(
        "../inc/core/shader/glsl/water_pipeline/heightmap_shader/"
        "heightmap_shader.vs",
        "../inc/core/shader/glsl/water_pipeline/heightmap_shader/"
        "heightmap_shader.fs");
}

void PoolGeometryProxy::bake(std::unique_ptr<Model> &scene) {
    GLint oldViewport[4];
    glGetIntegerv(GL_VIEWPORT, oldViewport);

    glBindFramebuffer(GL_FRAMEBUFFER, _FBO);
    glViewport(0, 0, _resolution.x, _resolution.y);
    glClearColor(-1000.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);

    _shader->use();
    _shader->setMat4("projection", _orthoProjection);
    _shader->setMat4("view", _viewMatrix);
    auto model = glm::mat4(1.0f);
    _shader->setMat4("model", model);
    scene->draw(*_shader);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(oldViewport[0], oldViewport[1], oldViewport[2], oldViewport[3]);
}

void PoolGeometryProxy::bindToShader(ComputeShader &shader, int textureUnit) {
    glActiveTexture(GL_TEXTURE0 + textureUnit);
    glBindTexture(GL_TEXTURE_2D, _heightMap);

    shader.setInt("uFloorHeightMap", textureUnit);
    shader.setVec2f("uMapOffset", _mapOffset);
    shader.setVec2f("uMapSize", _mapSize);
}

unsigned int PoolGeometryProxy::getHeightMapID() { return _heightMap; }
} // namespace mgr