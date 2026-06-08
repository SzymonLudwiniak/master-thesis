#include "configuration/configuration.hpp"

namespace mgr {
float Configuration::uNoiseScale = 0.72f;
float Configuration::uWaveHeight = 0.09f;
float Configuration::uTimeSpeed = 0.2f;
float Configuration::uCellSize = 0.05f;

glm::vec3 Configuration::uLightDirection = {0.0f, -1.0f, 0.0f};
glm::vec3 Configuration::uRayCasterPosition = {0.0f, 0.0f, 0.0f};

float Configuration::uRadiusMultiplier = 4.9f;
float Configuration::uIntensityTreshold = 25.27f;

float Configuration::zNear = 0.1f;
float Configuration::zFar = 100.0f;
glm::mat4 Configuration::projection = glm::mat4(1);

const unsigned int Configuration::gridX = 32;
const unsigned int Configuration::gridY = 32;
const unsigned int Configuration::gridZ = 32;
const unsigned int Configuration::clustersCount =
    Configuration::gridX * Configuration::gridY * Configuration::gridZ;
const unsigned int Configuration::maxGlobalLightIndices = 5000000;

const unsigned int Configuration::vplBufferBindingPoint = 1;
const unsigned int Configuration::gridBufferBindingPoint = 2;
const unsigned int Configuration::vplCounterBindingPoint = 3;

const unsigned int Configuration::lightBufferBindingPoint = 11;
const unsigned int Configuration::clusterBufferBindingPoint = 12;
const unsigned int Configuration::lightIndexBufferBindingPoint = 13;
const unsigned int Configuration::globalIndexBindingPoint = 14;

Configuration::Pipeline Configuration::pipeline =
    Configuration::Pipeline::MERGER;

glm::vec3 Configuration::waterPosition = glm::vec3(11.8f, -1.0f, -33.0f);
glm::ivec2 Configuration::waterResolution = glm::ivec2(512, 512);
glm::vec2 Configuration::waterSize = glm::vec2(20.0f, 29.9f);
} // namespace mgr