#include "engine/engine.hpp"
#include <GLFW/glfw3.h>
#include <cstdlib>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/quaternion_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <memory>
#include <iostream>

#include "light/light_source/light_source.hpp"
#include "ui/menu_window/menu_window.hpp"

#include "utility/benchmarker/benchmarker.hpp"
#include "utility/benchmarker/shader_benchmarker.hpp"
#include "water/water_renderer/water_renderer.hpp"

#include "configuration/configuration.hpp"

namespace mgr {
using std::make_unique;

std::shared_ptr<Engine> Engine::_instance = nullptr;

std::shared_ptr<Engine> Engine::getInstance() {
    if (!_instance) {
        _instance = std::shared_ptr<Engine>(new Engine());
    }
    return _instance;
}

bool Engine::init() {
    srand(time(NULL));
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    auto winOpt = Window::create(1920, 1080, "kalstyka wody");
    if (!winOpt) {
        std::cerr << "Failed to create a window!" << std::endl;
        return false;
    }
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        return false;
    }

    _window = std::make_unique<Window>(std::move(*winOpt));
    auto winSize = _window->getFramebufferSize();
    _window->setViewport(winSize.x, winSize.y);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_PROGRAM_POINT_SIZE);

    _camera =
        make_unique<Camera>(glm::vec3(8.72467f, 13.4373f, -20.4071f),
                            glm::vec3(0.0f, 1.0f, 0.0f), -0.2311f, -53.66f);
    glfwSetInputMode(_window->getGLFWwindow(), GLFW_CURSOR,
                     GLFW_CURSOR_DISABLED);
    glfwSetCursorPosCallback(_window->getGLFWwindow(), mouseCb);

    _timer = std::make_unique<Timer>();

    _defferedRenderer =
        std::make_unique<DeferredRenderer>(winSize.x, winSize.y);

    _waterRenderer = std::make_unique<WaterRenderer>(
        Configuration::waterPosition, Configuration::waterResolution,
        Configuration::waterSize);
    initScene();
    _waterRenderer->bakePoolGeometry(_scene);

    Configuration::projection =
        glm::perspective(glm::radians(45.0f),
                         float(_instance->_window->getFramebufferSize().x) /
                             _instance->_window->getFramebufferSize().y,
                         Configuration::zNear, Configuration::zFar);

    _benchmarker = std::make_unique<Benchmarker>(10, 3.0f, 10.0f);
    return true;
}

void Engine::run() {
    glm::mat4 model = glm::mat4(1.0f);

    Shader centerCrossShader(
        "../inc/core/shader/glsl/debug_pipeline/cross_shader/cross_shader.vs",
        "../inc/core/shader/glsl/debug_pipeline/cross_shader/cross_shader.fs");
    centerCrossShader.use();
    centerCrossShader.setMat4("model", model);

    Shader lightSourceShader("../inc/core/shader/glsl/debug_pipeline/"
                             "lightsource_shader/lightsource_shader.vs",
                             "../inc/core/shader/glsl/debug_pipeline/"
                             "lightsource_shader/lightsource_shader.fs");
    lightSourceShader.use();
    lightSourceShader.setMat4("model", model);

    MenuWindow menuWindow(_window->getGLFWwindow());

    _lightManager->rebuildLighting();

    _benchmarker->startBenchmark();
    while (!_window->shouldClose()) {
        _timer->saveTime();
        _benchmarker->updateBenchmark(_timer->getDeltaTime());
        _window->clear(0.1, 0.1, 0.3, 1.0);

        auto view = _camera->GetViewMatrix();

        centerCrossShader.use();
        centerCrossShader.setMat4("view", view);
        centerCrossShader.setMat4("projection", Configuration::projection);

        lightSourceShader.use();
        lightSourceShader.setMat4("view", view);
        lightSourceShader.setMat4("projection", Configuration::projection);

        _waterRenderer->update(_timer->getTime());
        glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT);

        _lightManager->resetClusterCounters();
        _lightManager->clusterVPLS(_waterRenderer->getVPLBuffer(),
                                   _waterRenderer->getVPLCounter(), view);

        _defferedRenderer->setGeometryMatrices(Configuration::projection, view,
                                               model);
        _defferedRenderer->renderGeometry(*_scene);

        _defferedRenderer->getLightingShader().use();
        _defferedRenderer->getLightingShader().setVec3f("viewPos",
                                                        _camera->getPosition());

        _defferedRenderer->getLightingShader().setMat4("view", view);
        _defferedRenderer->getLightingShader().setMat4(
            "projection", Configuration::projection);
        _defferedRenderer->getLightingShader().setFloat("zNear",
                                                        Configuration::zNear);
        _defferedRenderer->getLightingShader().setFloat("zFar",
                                                        Configuration::zFar);
        _defferedRenderer->getLightingShader().setUVec3(
            "gridSize", glm::uvec3(Configuration::gridX, Configuration::gridY,
                                   Configuration::gridZ));

        _lightManager->sendLighting(_defferedRenderer->getLightingShader());
        glBindBufferBase(GL_SHADER_STORAGE_BUFFER,
                         Configuration::vplBufferBindingPoint,
                         _waterRenderer->getVPLBuffer());
        glBindBufferBase(GL_SHADER_STORAGE_BUFFER,
                         Configuration::vplCounterBindingPoint,
                         _waterRenderer->getVPLCounter());
        _defferedRenderer->renderLight();
        _defferedRenderer->draw();
        _defferedRenderer->copyGeometryDepthToDefaultFramebuffer();

        _lightManager->sendLighting(_waterRenderer->getRenderShader());

        _waterRenderer->setGeometryMatrices(Configuration::projection, view,
                                            model, _camera->getPosition());
        _waterRenderer->draw();

        _centerCross->draw(centerCrossShader);
        _lightManager->drawGimballs(lightSourceShader);

        menuWindow.setFps(_timer->getDeltaTime());
        menuWindow.draw();

        processInput();
        _window->swapBuffers();
        _window->pollEvents();
        if (_benchmarker->isFinished()) {
            break;
        }
    }
    glfwTerminate();
}

void Engine::processInput() {
    if (glfwGetKey(_window->getGLFWwindow(), GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        _defferedRenderer.reset();
        _waterRenderer.reset();
        glfwSetWindowShouldClose(_window->getGLFWwindow(), true);
    }

    if (glfwGetKey(_window->getGLFWwindow(), GLFW_KEY_W) == GLFW_PRESS) {
        _camera->ProcessKeyboard(Camera::Movement::FORWARD,
                                 _timer->getDeltaTime());
    }
    if (glfwGetKey(_window->getGLFWwindow(), GLFW_KEY_S) == GLFW_PRESS) {
        _camera->ProcessKeyboard(Camera::Movement::BACKWARD,
                                 _timer->getDeltaTime());
    }
    if (glfwGetKey(_window->getGLFWwindow(), GLFW_KEY_A) == GLFW_PRESS) {
        _camera->ProcessKeyboard(Camera::Movement::LEFT,
                                 _timer->getDeltaTime());
    }
    if (glfwGetKey(_window->getGLFWwindow(), GLFW_KEY_D) == GLFW_PRESS) {
        _camera->ProcessKeyboard(Camera::Movement::RIGHT,
                                 _timer->getDeltaTime());
    }
}

void Engine::initScene() {
    _centerCross = std::make_unique<CenterCross>();
    _lightManager = std::make_unique<LightManager>();
    _scene = std::make_unique<Model>("../assets/closed_pool/pool.obj");

    float r = 0.5;
    float g = 0.5;
    float b = 0.5;
    float i = 10.0;
    float dr = 0.15;
    float dg = 0.15;
    float db = 0.15;
    LightSource l = LightSource(
        {glm::vec4(
             Configuration::waterPosition.x + Configuration::waterSize.x / 2,
             Configuration::waterPosition.y + 25.0f,
             Configuration::waterPosition.z + Configuration::waterSize.y / 2,
             10000.0f),
         glm::vec4(r, g, b, i), glm::vec4(dr, dg, db, 0.0),
         glm::vec4(0.1, 0.1, 0.1, 0.0)});
    _lightManager->addLight(l);
    std::cout << r << " " << g << " " << b << " spec: " << dr << " " << dg
              << " " << db << "\n";
    // clang-format off
//     for(int i = 0; i < 100; i++) {
//         auto light = LightSource({
// glm::vec4(float(rand() % 50 - 25) , float(rand() % 100) / 10 , float(rand() % 50 - 25) , (rand() % 80) + 1),
// glm::vec4(float(rand()) / RAND_MAX, float(rand()) / RAND_MAX, float(rand()) / RAND_MAX, float(rand()) / RAND_MAX),
//           glm::vec4(float(rand()) / RAND_MAX / 5, float(rand()) / RAND_MAX / 5, float(rand()) / RAND_MAX / 5, 0.0),
//          glm::vec4(float(rand()) / (RAND_MAX - RAND_MAX / 3), float(rand()) / (RAND_MAX - RAND_MAX / 3), float(rand()) / (RAND_MAX - RAND_MAX / 3), 0.0)
//         });
//         _lightManager->addLight(light);
//     }
    // clang-format on
}

void Engine::cleanup() {
    _waterRenderer.reset();
    _defferedRenderer.reset();
    _lightManager.reset();
}

void Engine::mouseCb(GLFWwindow *window, double xPos, double yPos) {
    static double lastX = _instance->_window->getFramebufferSize().x / 2.0f;
    static double lastY = _instance->_window->getFramebufferSize().y / 2.0f;
    static bool firstMouse = true;

    if (firstMouse) {
        lastX = xPos;
        lastY = yPos;
        firstMouse = false;
    }
    double xOffset = xPos - lastX;
    double yOffset = lastY - yPos;

    lastX = xPos;
    lastY = yPos;

    // _instance->_camera->ProcessMouseMovement(xOffset, yOffset, true);
}
} // namespace mgr