#pragma once

#include "core/model/mesh/mesh.hpp"
#include "core/shader/compute_shader.hpp"
#include "water/caustics/caustics_generator.hpp"
#include "water/caustics/pool_geometry_proxy/pool_geometry_proxy.hpp"

#include <memory>

namespace mgr {
class WaterRenderer {
  public:
    WaterRenderer(const glm::vec3 &position, const glm::ivec2 &resolution,
                  const glm::vec2 &size);
    ~WaterRenderer();

    void update(float time);
    void draw();
    void setGeometryMatrices(glm::mat4 &projection, glm::mat4 &view,
                             glm::mat4 &model, const glm::vec3 &viewPos);
    void bakePoolGeometry(std::unique_ptr<Model> &scene);
    Shader &getRenderShader();

    unsigned int getHeightMapID();
    unsigned int getVPLBuffer();
    unsigned int getVPLCounter();
    unsigned int getRayCount();

  private:
    glm::vec3 _position;
    glm::ivec2 _resolution;
    glm::vec2 _size;

    std::unique_ptr<ComputeShader> _computeShader;
    std::unique_ptr<Shader> _renderShader;
    std::unique_ptr<Mesh> _mesh;
    std::unique_ptr<CausticsGenerator> _causticsGenerator;
    std::unique_ptr<PoolGeometryProxy> _poolGeometryProxy;

    std::vector<glm::vec4> _waves;
    unsigned int _heightMapTexture;

    void initShaders();
    void generateTexture();
    Mesh generateMesh(const glm::vec3 &position, const glm::ivec2 &resolution,
                      const glm::vec2 &size);
    void generateWaves(const glm::vec2 &size);
};

} // namespace mgr