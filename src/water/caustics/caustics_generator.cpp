#include "caustics/caustics_generator.hpp"

#include <cstdint>
#include <glm/fwd.hpp>
#include <memory>

#include "caustics/structures/vpl.hpp"
#include "configuration/configuration.hpp"
#include "shader/compute_shader.hpp"
#include "window/window.hpp"
#include "utility/benchmarker/shader_benchmarker.hpp"

namespace mgr {
CausticsGenerator::CausticsGenerator(const glm::vec3 &gridSize,
                                     const glm::vec3 &waterPosition,
                                     const glm::ivec2 &resolution)
    : _gridSize(gridSize), _waterPosition(waterPosition),
      _resolution(resolution) {
    _scatterShader = std::make_unique<ComputeShader>(
        "../inc/core/shader/glsl/compute_pipeline/vpl_generator_shader/"
        "vpl_scatter_shader.comp");
    _mergerShader = std::make_unique<ComputeShader>(
        "../inc/core/shader/glsl/compute_pipeline/vpl_generator_shader/"
        "vpl_merger_shader.comp");
    _noMergeVplShader = std::make_unique<ComputeShader>(
        "../inc/core/shader/glsl/compute_pipeline/vpl_generator_shader/"
        "vpl_no_merge_shader.comp");

    auto rayCount = _resolution.x * _resolution.y;
    auto vplBufferSize = rayCount * sizeof(VPL);

    glGenBuffers(1, &_vplSSBO);
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, _vplSSBO);
    glBufferData(GL_SHADER_STORAGE_BUFFER, vplBufferSize, NULL,
                 GL_DYNAMIC_DRAW);

    _gridResolution =
        glm::uvec3(glm::ceil(_gridSize.x / Configuration::uCellSize),
                   glm::ceil(_gridSize.y / Configuration::uCellSize),
                   glm::ceil(_gridSize.z / Configuration::uCellSize));
    auto totalCells = _gridResolution.x * _gridResolution.y * _gridResolution.z;

    auto gridBufferSize = totalCells * sizeof(unsigned int) * 4;
    glGenBuffers(1, &_gridSSBO);
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, _gridSSBO);
    glBufferData(GL_SHADER_STORAGE_BUFFER, gridBufferSize, NULL,
                 GL_DYNAMIC_COPY);

    glGenBuffers(1, &_counterSSBO);
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, _counterSSBO);
    glBufferData(GL_SHADER_STORAGE_BUFFER, sizeof(uint32_t), NULL,
                 GL_DYNAMIC_DRAW);

    glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
}

CausticsGenerator::~CausticsGenerator() {
    if (_vplSSBO) {
        glDeleteBuffers(1, &_vplSSBO);
    }
    if (_gridSSBO) {
        glDeleteBuffers(1, &_gridSSBO);
    }
    if (_counterSSBO) {
        glDeleteBuffers(1, &_counterSSBO);
    }
}

void CausticsGenerator::generate(unsigned int heightMapID,
                                 const glm::vec3 &lightDirection,
                                 PoolGeometryProxy &poolProxy) {

    uint32_t zero = 0;
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, _gridSSBO);
    glClearBufferData(GL_SHADER_STORAGE_BUFFER, GL_R32UI, GL_RED_INTEGER,
                      GL_UNSIGNED_INT, &zero);

    // Zero out the VPL counter for the extraction pass
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, _counterSSBO);
    glClearBufferData(GL_SHADER_STORAGE_BUFFER, GL_R32UI, GL_RED_INTEGER,
                      GL_UNSIGNED_INT, &zero);
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, _vplSSBO);
    glClearBufferData(GL_SHADER_STORAGE_BUFFER, GL_R32UI, GL_RED_INTEGER,
                      GL_UNSIGNED_INT, &zero);

    if (Configuration::pipeline == Configuration::Pipeline::MERGER) {
        _scatterShader->use();

        _scatterShader->setVec3f("uGridOrigin", _waterPosition);
        _scatterShader->setUVec3("uGridRes", _gridResolution);
        _scatterShader->setFloat("uCellSize", Configuration::uCellSize);

        _scatterShader->setInt("gHeightMap", 0);
        // floor height map
        poolProxy.bindToShader(*_scatterShader, 1);

        _scatterShader->setVec3f("uLightDirection", lightDirection);
        _scatterShader->setFloat("uVplOffset", 0.05f);
        _scatterShader->setVec3f("uRayCasterPosition",
                                 Configuration::uRayCasterPosition);

        auto waterSize = glm::vec2(_gridSize.x, _gridSize.z);
        _scatterShader->setVec2f(
            "uMapOffset",
            glm::vec2(_waterPosition.x,
                      _waterPosition.z)); // Usually matches water pos
        _scatterShader->setVec2f("uMapSize", waterSize);
        _scatterShader->setVec2f("uWaterSize", waterSize);
        _scatterShader->setVec3f("uWaterPosition", _waterPosition);

        glBindBufferBase(GL_SHADER_STORAGE_BUFFER,
                         Configuration::gridBufferBindingPoint, _gridSSBO);
        glBindBufferBase(GL_SHADER_STORAGE_BUFFER,
                         Configuration::vplCounterBindingPoint, _counterSSBO);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, heightMapID);

        auto scatterGroups =
            glm::ivec2((_resolution.x + 15) / 16, (_resolution.y + 15) / 16);

        auto key = ShaderBenchmarker::startMeasure("SCATTER_SHADER");
        glDispatchCompute(scatterGroups.x, scatterGroups.y, 1);
        glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT |
                        GL_ATOMIC_COUNTER_BARRIER_BIT);
        ShaderBenchmarker::stopMeasure(key);

        //////////////////////////////////////////////////////////////////////////////////

        _mergerShader->use();

        _mergerShader->setInt("gHeightMap", 0);

        poolProxy.bindToShader(*_mergerShader, 1);

        _mergerShader->setVec3f("uGridOrigin", _waterPosition);
        _mergerShader->setUVec3("uGridRes", _gridResolution);
        _mergerShader->setFloat("uCellSize", Configuration::uCellSize);
        _mergerShader->setFloat("uRadiusMultiplier",
                                Configuration::uRadiusMultiplier);
        _mergerShader->setFloat("uIntensityTreshold",
                                Configuration::uIntensityTreshold);
        glBindBufferBase(GL_SHADER_STORAGE_BUFFER,
                         Configuration::vplBufferBindingPoint, _vplSSBO);
        glBindBufferBase(GL_SHADER_STORAGE_BUFFER,
                         Configuration::gridBufferBindingPoint, _gridSSBO);
        glBindBufferBase(GL_SHADER_STORAGE_BUFFER,
                         Configuration::vplCounterBindingPoint, _counterSSBO);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, heightMapID);

        auto mergerGroups =
            glm::ivec3((_gridResolution.x + 7) / 8, (_gridResolution.y + 7) / 8,
                       (_gridResolution.z + 7) / 8);

        key = ShaderBenchmarker::startMeasure("MERGER_VPL_SHADER");
        glDispatchCompute(mergerGroups.x, mergerGroups.y, mergerGroups.z);
        glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT |
                        GL_ATOMIC_COUNTER_BARRIER_BIT);
        ShaderBenchmarker::stopMeasure(key);
        ShaderBenchmarker::readSSBOValueUint("VPLCount", _counterSSBO);

    } else {
        _noMergeVplShader->use();

        _noMergeVplShader->setVec3f("uGridOrigin", _waterPosition);
        _noMergeVplShader->setUVec3("uGridRes", _gridResolution);
        _noMergeVplShader->setFloat("uCellSize", Configuration::uCellSize);
        _noMergeVplShader->setFloat("uRadiusMultiplier",
                                    Configuration::uRadiusMultiplier);

        _noMergeVplShader->setInt("gHeightMap", 0);
        // floor height map
        poolProxy.bindToShader(*_noMergeVplShader, 1);

        _noMergeVplShader->setVec3f("uLightDirection", lightDirection);
        _noMergeVplShader->setFloat("uVplOffset", 0.05f);

        auto waterSize = glm::vec2(_gridSize.x, _gridSize.z);
        _noMergeVplShader->setVec2f(
            "uMapOffset",
            glm::vec2(_waterPosition.x,
                      _waterPosition.z)); // Usually matches water pos
        _noMergeVplShader->setVec2f("uMapSize", waterSize);
        _noMergeVplShader->setVec2f("uWaterSize", waterSize);
        _noMergeVplShader->setVec3f("uWaterPosition", _waterPosition);
        _noMergeVplShader->setVec3f("uRayCasterPosition",
                                    Configuration::uRayCasterPosition);

        glBindBufferBase(GL_SHADER_STORAGE_BUFFER,
                         Configuration::vplBufferBindingPoint, _vplSSBO);
        glBindBufferBase(GL_SHADER_STORAGE_BUFFER,
                         Configuration::vplCounterBindingPoint, _counterSSBO);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, heightMapID);

        auto scatterGroups =
            glm::ivec2((_resolution.x + 15) / 16, (_resolution.y + 15) / 16);

        auto key = ShaderBenchmarker::startMeasure("NO_MERGE_VPL_SHADER");
        glDispatchCompute(scatterGroups.x, scatterGroups.y, 1);
        glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT |
                        GL_ATOMIC_COUNTER_BARRIER_BIT);
        ShaderBenchmarker::stopMeasure(key);
        ShaderBenchmarker::readSSBOValueUint("VPLCount", _counterSSBO);
    }
}

unsigned int CausticsGenerator::getVPLBuffer() { return _vplSSBO; }

unsigned int CausticsGenerator::getRayCount() {
    return _resolution.x * _resolution.y;
}

unsigned int CausticsGenerator::getCounterSSBO() { return _counterSSBO; }

} // namespace mgr