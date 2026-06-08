#pragma once

#include <glm/glm.hpp>

#define COMPUTE_ANALYSIS 1

namespace mgr {
struct Configuration {
    // -------[ UNIFORMS ]--------
    // voronoi parameters
    static float uNoiseScale;
    static float uWaveHeight;
    static float uTimeSpeed;
    static float uCellSize;

    // vpl scatter parameters
    static glm::vec3 uLightDirection;
    static glm::vec3 uRayCasterPosition;

    // vpl merger parameters
    static float uRadiusMultiplier;
    static float uIntensityTreshold;

    // projection parameters
    static float zNear;
    static float zFar;
    static glm::mat4 projection;

    // clustering parameters
    static const unsigned int gridX;
    static const unsigned int gridY;
    static const unsigned int gridZ;
    static const unsigned int clustersCount;
    static const unsigned int maxGlobalLightIndices;

    // SSBOs bindings
    // VPL merging
    static const unsigned int vplBufferBindingPoint;
    static const unsigned int gridBufferBindingPoint;
    static const unsigned int vplCounterBindingPoint;
    // lights
    static const unsigned int lightBufferBindingPoint;
    // Clustered lighting
    static const unsigned int clusterBufferBindingPoint;
    static const unsigned int lightIndexBufferBindingPoint;
    static const unsigned int globalIndexBindingPoint;

    // pipeline configuration
    enum class Pipeline { BRUTE_FORCE, NO_MERGE, MERGER };
    static Pipeline pipeline;

    // scene parameters
    static glm::vec3 waterPosition;
    static glm::ivec2 waterResolution;
    static glm::vec2 waterSize;
};
} // namespace mgr