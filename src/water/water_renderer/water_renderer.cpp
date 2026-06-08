#include "water_renderer/water_renderer.hpp"
#include "caustics/caustics_generator.hpp"
#include "caustics/pool_geometry_proxy/pool_geometry_proxy.hpp"
#include "model/structures/vertex.hpp"
#include "utility/texture_from_file.hpp"
#include "utility/benchmarker/shader_benchmarker.hpp"
#include "window/window.hpp"
#include "configuration/configuration.hpp"

#include <glm/ext/quaternion_geometric.hpp>
#include <iostream>
#include <memory>
#include <random>
#include <cmath>
namespace mgr {
WaterRenderer::WaterRenderer(const glm::vec3 &position,
                             const glm::ivec2 &resolution,
                             const glm::vec2 &size)
    : _position(position), _resolution(resolution), _size(size) {
    initShaders();
    generateTexture();
    generateWaves(size);
    _mesh = std::make_unique<Mesh>(generateMesh(position, resolution, size));

    glm::vec3 poolCenter =
        position + glm::vec3(size.x * 0.5f, 0.0f, size.y * 0.5f);
    _poolGeometryProxy =
        std::make_unique<PoolGeometryProxy>(size, poolCenter, resolution);
}

WaterRenderer::~WaterRenderer() { glDeleteTextures(1, &_heightMapTexture); }

void WaterRenderer::update(float time) {
    _computeShader->use();

    _computeShader->setFloat("uTime", time);
    _computeShader->setInt("uWaveCount", _waves.size());
    _computeShader->setVec2f("uPlaneSize", _size);
    _computeShader->setFloat("uNoiseScale", Configuration::uNoiseScale);
    _computeShader->setFloat("uWaveHeight", Configuration::uWaveHeight);
    _computeShader->setFloat("uTimeSpeed", Configuration::uTimeSpeed);

    auto groups =
        glm::ivec2((_resolution.x + 15) / 16, (_resolution.y + 15) / 16);
    auto key = ShaderBenchmarker::startMeasure("VORONOI_SHADER");
    glDispatchCompute(groups.x, groups.y, 1);
    glMemoryBarrier(GL_SHADER_IMAGE_ACCESS_BARRIER_BIT);
    ShaderBenchmarker::stopMeasure(key);
    _causticsGenerator->generate(
        getHeightMapID(), Configuration::uLightDirection, *_poolGeometryProxy);
}

void WaterRenderer::draw() {
    _renderShader->use();

    glActiveTexture(GL_TEXTURE10);
    glBindTexture(GL_TEXTURE_2D, _heightMapTexture);
    _renderShader->setInt("gHeightMap", 10);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    _mesh->draw(*_renderShader);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}

void WaterRenderer::setGeometryMatrices(glm::mat4 &projection, glm::mat4 &view,
                                        glm::mat4 &model,
                                        const glm::vec3 &viewPos) {
    _renderShader->use();
    _renderShader->setMat4("projection", projection);
    _renderShader->setMat4("view", view);
    _renderShader->setMat4("model", model);
    _renderShader->setVec3f("viewPos", viewPos);
}

void WaterRenderer::bakePoolGeometry(std::unique_ptr<Model> &scene) {
    _poolGeometryProxy->bake(scene);
    auto heightMapID = _poolGeometryProxy->getHeightMapID();

    glBindTexture(GL_TEXTURE_2D, heightMapID);
    int width, height;
    glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_WIDTH, &width);
    glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_HEIGHT, &height);
    std::vector<float> heightMapData(width * height);

    glGetTexImage(GL_TEXTURE_2D, 0, GL_RED, GL_FLOAT, heightMapData.data());

    float deepest = 1000.0f;
    float voidValue = -1000.0f;
    for (auto height : heightMapData) {
        if (deepest > height && height > voidValue)
            deepest = height;
    }
    std::cout << "deepest: " << deepest << "\n";

    float gridDepth = (_position.y - deepest) + 0.2f;
    _causticsGenerator = std::make_unique<CausticsGenerator>(
        glm::vec3(_size.x, gridDepth, _size.y), _position, _resolution);

    float cellSize = 0.2f;
    glm::vec3 gridSize = glm::vec3(_size.x, gridDepth, _size.y);

    glm::uvec3 uGridRes = glm::uvec3(glm::ceil(gridSize.x / cellSize),
                                     glm::ceil(gridSize.y / cellSize),
                                     glm::ceil(gridSize.z / cellSize));

    auto totalCells = uGridRes.x * uGridRes.y * uGridRes.z;
    std::size_t gridBufferSize = totalCells * sizeof(totalCells);

    glBindTexture(GL_TEXTURE_2D, 0);
}

Shader &WaterRenderer::getRenderShader() { return *_renderShader; }

unsigned int WaterRenderer::getHeightMapID() { return _heightMapTexture; }

void WaterRenderer::initShaders() {
    _computeShader = std::make_unique<ComputeShader>(
        "../inc/core/shader/glsl/compute_pipeline/gerstner_shader/"
        "gerstner_shader.comp");
    _renderShader = std::make_unique<Shader>(
        "../inc/core/shader/glsl/water_pipeline/water_shader/"
        "water_shader.vs",
        "../inc/core/shader/glsl/water_pipeline/water_shader/"
        "water_shader.fs");
}

void WaterRenderer::generateTexture() {
    glGenTextures(1, &_heightMapTexture);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, _heightMapTexture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA32F, _resolution.x, _resolution.y, 0,
                 GL_RGBA, GL_FLOAT, NULL);
    glBindImageTexture(0, _heightMapTexture, 0, GL_FALSE, 0, GL_WRITE_ONLY,
                       GL_RGBA32F);
}

Mesh WaterRenderer::generateMesh(const glm::vec3 &position,
                                 const glm::ivec2 &resolution,
                                 const glm::vec2 &size) {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    std::vector<Texture> textures;

    glm::vec2 step;
    step.x = size.x / resolution.x;
    step.y = size.y / resolution.y;

    // second vector parameter is y but we work in x z coords
    for (int z = 0; z <= resolution.y; z++) {
        for (int x = 0; x <= resolution.x; x++) {
            Vertex v;
            v.position.x = position.x + x * step.x;
            v.position.y = position.y;
            v.position.z = position.z + z * step.y; // again y is our z :/

            v.normal = glm::vec3(0.0f, 1.0f, 0.0f); // normals point up initialy

            v.texCoords.x = float(x) / resolution.x;
            v.texCoords.y =
                float(z) / resolution.y; // and again y and z mean the same here
            vertices.push_back(v);
        }
    }
    for (int z = 0; z < resolution.y; z++) {
        for (int x = 0; x < resolution.x; x++) {
            unsigned int topLeft = z * (resolution.x + 1) + x;
            unsigned int topRight = topLeft + 1;
            unsigned int bottomLeft = (z + 1) * (resolution.x + 1) + x;
            unsigned int bottomRight = bottomLeft + 1;

            indices.push_back(topLeft);
            indices.push_back(bottomLeft);
            indices.push_back(topRight);

            indices.push_back(topRight);
            indices.push_back(bottomLeft);
            indices.push_back(bottomRight);
        }
    }

    std::cout << "vertices: " << vertices.size()
              << " indices: " << indices.size() << std::endl;
    Texture texture;
    texture.id = textureFromFile("water_diffuse2.png", "../assets");
    texture.type = "texture_diffuse";
    texture.path = "../assets/water_diffuse2.png";
    textures.push_back(texture);
    texture.id = textureFromFile("water_specular.png", "../assets");
    texture.type = "texture_specular";
    texture.path = "../assets/water_specular.png";
    textures.push_back(texture);
    return Mesh(vertices, indices, textures);
}

void WaterRenderer::generateWaves(const glm::vec2 &size) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dis(-1.0f, 1.0f);

    float baseWaveLength = size.x / 3.0f;
    float baseSteepness = 0.15f;

    glm::vec2 windDirection = glm::normalize(glm::vec2(1.0f, 0.4f));
    float windAngle = atan2(windDirection.y, windDirection.x);

    float waveLengthReductor = 0.82f;
    float steepnessReductor = 0.85f;

    for (int i = 0; i < 16; i++) {
        float waveLength = baseWaveLength * pow(waveLengthReductor, i);
        float steepness = baseSteepness * pow(steepnessReductor, i);

        float spread = 0.5f + float(i) * 0.1f;
        float angleOffset = dis(gen) * spread;

        float finalAngle = windAngle + angleOffset;
        glm::vec2 direction = glm::vec2(cos(finalAngle), sin(finalAngle));
        _waves.push_back(
            glm::vec4(direction.x, direction.y, steepness, waveLength));
    }
}

unsigned int WaterRenderer::getVPLBuffer() {
    return _causticsGenerator->getVPLBuffer();
}
unsigned int WaterRenderer::getVPLCounter() {
    return _causticsGenerator->getCounterSSBO();
}
unsigned int WaterRenderer::getRayCount() {
    return _causticsGenerator->getRayCount();
}
} // namespace mgr
