#pragma once
#include <glm/glm.hpp>
#include <memory>

#include "water/caustics/pool_geometry_proxy/pool_geometry_proxy.hpp"
#include "core/shader/compute_shader.hpp"

namespace mgr {
class CausticsGenerator {
  public:
    CausticsGenerator(const glm::vec3 &gridSize, const glm::vec3 &waterPosition,
                      const glm::ivec2 &resolution);
    ~CausticsGenerator();

    void generate(unsigned int heightMapID, const glm::vec3 &lightDirection,
                  PoolGeometryProxy &poolProxy);
    unsigned int getVPLBuffer();
    unsigned int getRayCount();
    unsigned int getCounterSSBO();

  private:
    glm::vec3 _gridSize;
    glm::uvec3 _gridResolution;
    glm::vec3 _waterPosition;
    glm::ivec2 _resolution;
    std::unique_ptr<ComputeShader> _scatterShader;
    std::unique_ptr<ComputeShader> _mergerShader;
    std::unique_ptr<ComputeShader> _noMergeVplShader;
    unsigned int _vplSSBO;
    unsigned int _counterSSBO;
    unsigned int _gridSSBO;
};
} // namespace mgr