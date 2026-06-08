#pragma once

#include <memory>

#include "light/light_source/structures/light.hpp"
#include "shader/shader.hpp"
#include "shader/compute_shader.hpp"
#include "light/light_source/light_source.hpp"

namespace mgr {
class LightManager {
  public:
    LightManager();
    ~LightManager();
    void drawGimballs(Shader &shader);
    void rebuildLighting();
    void sendLighting(Shader &shader);

    void addLight(LightSource &lightSource);

    void resetClusterCounters();
    void clusterVPLS(unsigned int vplBufferSSBO, unsigned int vplCountSSBO,
                     glm::mat4 &view);

  private:
    std::unique_ptr<ComputeShader> _clusterCullingShader;

    unsigned int _lightBufferSSBO;

    unsigned int _clusterBufferSSBO;
    unsigned int _lightIndexBufferSSBO;
    unsigned int _globalIndexCountSSBO;

    std::vector<LightSource> _lightSources;
    std::vector<LightAttributes> _lightAttributes;

    unsigned int query;
};

} // namespace mgr