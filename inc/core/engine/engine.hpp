#pragma once

#include <memory>

#include "window/window.hpp"
#include "water/water_renderer/water_renderer.hpp"
#include "camera/camera.hpp"
#include "timer/timer.hpp"
#include "model/model.hpp"
#include "shader/deferred_renderer/deferred_renderer.hpp"
#include "light/light_manager/light_manager.hpp"
#include "ui/center_cross/center_cross.hpp"
#include "utility/benchmarker/benchmarker.hpp"

namespace mgr {
class Engine {
  public:
    static std::shared_ptr<Engine> getInstance();

    bool init();
    void run();
    void cleanup();

  private:
    std::unique_ptr<Window> _window;
    std::unique_ptr<Camera> _camera;
    std::unique_ptr<Timer> _timer;
    std::unique_ptr<Model> _scene;
    std::unique_ptr<CenterCross> _centerCross;
    std::unique_ptr<LightManager> _lightManager;
    std::unique_ptr<DeferredRenderer> _defferedRenderer;
    std::unique_ptr<WaterRenderer> _waterRenderer;
    std::unique_ptr<Benchmarker> _benchmarker;

    Engine() = default;

    void processInput();
    void initScene();

    static void mouseCb(GLFWwindow *window, double xPos, double yPos);
    static std::shared_ptr<Engine> _instance;
};
} // namespace mgr

// .hpp .h .hxx .hh
// .cpp .c .cxx .cc .tpp