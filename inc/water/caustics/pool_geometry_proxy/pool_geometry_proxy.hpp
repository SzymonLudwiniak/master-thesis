#pragma once

#include <glm/ext/matrix_clip_space.hpp>
#include <glm/glm.hpp>
#include <memory>

#include "core/model/model.hpp"
#include "core/shader/shader.hpp"
#include "shader/compute_shader.hpp"

namespace mgr {
class PoolGeometryProxy {
  public:
    PoolGeometryProxy(glm::vec2 poolSize, glm::vec3 poolCenter,
                      glm::vec2 resolution);

    void bake(std::unique_ptr<Model> &scene);
    void bindToShader(ComputeShader &shader, int textureUnit);

    unsigned int getHeightMapID();

  private:
    glm::mat4 _orthoProjection;
    glm::mat4 _viewMatrix;
    glm::vec2 _mapOffset;
    glm::vec2 _mapSize;
    glm::ivec2 _resolution;

    unsigned int _FBO;
    unsigned int _heightMap;
    unsigned int _rboDepth;

    std::unique_ptr<Shader> _shader;
};
} // namespace mgr