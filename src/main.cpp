#include "configuration/configuration.hpp"
#include "engine/engine.hpp"
#include "utility/benchmarker/shader_benchmarker.hpp"

#include <GLFW/glfw3.h>
#include <utility>

using cellSizeAndRadius = std::pair<float, float>;

int main() {

    auto engine = mgr::Engine::getInstance();
    // std::array<cellSizeAndRadius, 5> sizesAndIntensities{
    //     cellSizeAndRadius{0.05f, 4.9f}, cellSizeAndRadius{0.1f, 2.45f},
    //     cellSizeAndRadius{0.2f, 1.225f}, cellSizeAndRadius{0.5f, 0.6125f},
    //     cellSizeAndRadius{1.0f, 0.30625f}};
    // for (auto sizeAndIntensity : sizesAndIntensities) {
    mgr::Configuration::uCellSize = 0.1f;
    mgr::Configuration::uRadiusMultiplier = 2.45f;
    engine->init();
    engine->run();
    engine->cleanup();
    mgr::ShaderBenchmarker::resultsToCsv();
    // }
    return 0;
}