#pragma once

#include "shader/shader.hpp"
#include "model/model.hpp"

#include <glm/glm.hpp>

namespace mgr {
class DeferredRenderer {
  public:
    DeferredRenderer(unsigned int viewportWidth, unsigned int viewportHeight);
    ~DeferredRenderer();

    DeferredRenderer(const DeferredRenderer &) = delete;
    DeferredRenderer &operator=(const DeferredRenderer &) = delete;

    Shader &getGeometryShader();
    Shader &getLightingShader();

    void setGeometryMatrices(glm::mat4 &projection, glm::mat4 &view,
                             glm::mat4 &model);

    void renderGeometry(Model &model);
    void renderGeometry(Mesh &mesh);
    void renderLight();
    void copyGeometryDepthToDefaultFramebuffer();

    void draw();

  private:
    unsigned int _VAO;
    unsigned int _VBO;

    unsigned int _defferedRenderer;
    unsigned int _gPosition;
    unsigned int _gNormal;
    unsigned int _gAlbedoSpec;
    unsigned int _rboDepth;

    unsigned int _attachments[3];

    glm::ivec2 _viewportSize;

    Shader _geometryPass;
    Shader _lightingPass;
    Shader _lightingPassNoCluster;
};
} // namespace mgr