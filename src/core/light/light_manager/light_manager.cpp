#include "light/light_manager/light_manager.hpp"
#include "window/window.hpp"

#include "configuration/configuration.hpp"

#include "utility/benchmarker/shader_benchmarker.hpp"

namespace mgr {
LightManager::LightManager() {
    _lightAttributes.reserve(256);
    glGenBuffers(1, &_lightBufferSSBO);
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, _lightBufferSSBO);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER,
                     Configuration::lightBufferBindingPoint, _lightBufferSSBO);

    // clustered shading
    glGenBuffers(1, &_clusterBufferSSBO);
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, _clusterBufferSSBO);
    glBufferData(GL_SHADER_STORAGE_BUFFER,
                 Configuration::clustersCount * 2 * sizeof(unsigned int),
                 nullptr, GL_DYNAMIC_DRAW);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER,
                     Configuration::clusterBufferBindingPoint,
                     _clusterBufferSSBO);

    glGenBuffers(1, &_lightIndexBufferSSBO);
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, _lightIndexBufferSSBO);
    glBufferData(GL_SHADER_STORAGE_BUFFER,
                 Configuration::maxGlobalLightIndices * 2 *
                     sizeof(unsigned int),
                 nullptr, GL_DYNAMIC_DRAW);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER,
                     Configuration::lightIndexBufferBindingPoint,
                     _lightIndexBufferSSBO);

    glGenBuffers(1, &_globalIndexCountSSBO);
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, _globalIndexCountSSBO);
    glBufferData(GL_SHADER_STORAGE_BUFFER, sizeof(unsigned int), nullptr,
                 GL_DYNAMIC_DRAW);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER,
                     Configuration::globalIndexBindingPoint,
                     _globalIndexCountSSBO);

    glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);

    _clusterCullingShader = std::make_unique<ComputeShader>(
        "../inc/core/shader/glsl/compute_pipeline/cluster_culling_shader/"
        "cluster_culling_shader.comp");

    glGenQueries(1, &query);
}

LightManager::~LightManager() {
    if (_lightBufferSSBO) {
        glDeleteBuffers(1, &_lightBufferSSBO);
    }
    if (_clusterBufferSSBO) {
        glDeleteBuffers(1, &_clusterBufferSSBO);
    }
    if (_lightIndexBufferSSBO) {
        glDeleteBuffers(1, &_lightIndexBufferSSBO);
    }
    if (_globalIndexCountSSBO) {
        glDeleteBuffers(1, &_globalIndexCountSSBO);
    }
}

void LightManager::drawGimballs(Shader &shader) {
    shader.use();
    for (auto &lightSource : _lightSources) {
        lightSource.draw(shader);
    }
}

void LightManager::rebuildLighting() {
    _lightAttributes.clear();
    for (auto &lightSource : _lightSources) {
        _lightAttributes.push_back(lightSource.getAttributes());
    }
}

void LightManager::sendLighting(Shader &shader) {
    shader.use();
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, _lightBufferSSBO);
    glBufferData(GL_SHADER_STORAGE_BUFFER,
                 _lightAttributes.size() * sizeof(LightAttributes),
                 _lightAttributes.data(), GL_DYNAMIC_DRAW);
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER,
                     Configuration::lightBufferBindingPoint, _lightBufferSSBO);

    shader.setInt("lightCount", (int)_lightAttributes.size());
}

void LightManager::addLight(LightSource &lightSource) {
    _lightSources.push_back(lightSource);
}

void LightManager::resetClusterCounters() {
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, _globalIndexCountSSBO);
    unsigned int startNode = 1;
    glBufferSubData(GL_SHADER_STORAGE_BUFFER, 0, sizeof(unsigned int),
                    &startNode);
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);

    glBindBuffer(GL_SHADER_STORAGE_BUFFER, _clusterBufferSSBO);
    unsigned int zero = 0;
    glClearBufferData(GL_SHADER_STORAGE_BUFFER, GL_R32UI, GL_RED_INTEGER,
                      GL_UNSIGNED_INT, &zero);

    glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
}

void LightManager::clusterVPLS(unsigned int vplBufferSSBO,
                               unsigned int vplCountSSBO, glm::mat4 &view) {
    _clusterCullingShader->use();

    _clusterCullingShader->setMat4("view", view);
    _clusterCullingShader->setMat4("projection", Configuration::projection);
    _clusterCullingShader->setFloat("zNear", Configuration::zNear);
    _clusterCullingShader->setFloat("zFar", Configuration::zFar);
    _clusterCullingShader->setUVec3(
        "gridSize", glm::uvec3(Configuration::gridX, Configuration::gridY,
                               Configuration::gridZ));

    glBindBufferBase(GL_SHADER_STORAGE_BUFFER,
                     Configuration::vplBufferBindingPoint, vplBufferSSBO);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER,
                     Configuration::vplCounterBindingPoint, vplCountSSBO);

    glBindBufferBase(GL_SHADER_STORAGE_BUFFER,
                     Configuration::clusterBufferBindingPoint,
                     _clusterBufferSSBO);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER,
                     Configuration::lightIndexBufferBindingPoint,
                     _lightIndexBufferSSBO);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER,
                     Configuration::globalIndexBindingPoint,
                     _globalIndexCountSSBO);

    int maxVPLs = 500000;
    int numGroups = (maxVPLs + 255) / 256;

    auto key = ShaderBenchmarker::startMeasure("CLUSTER_CULLING");
    glDispatchCompute(numGroups, 1, 1);
    glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT);
    ShaderBenchmarker::stopMeasure(key);
}
} // namespace mgr