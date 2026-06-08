#include "timer/timer.hpp"

#include <GLFW/glfw3.h>

namespace mgr {
Timer::Timer() : _currTime(glfwGetTime()) {}

double Timer::getTime() { return glfwGetTime(); }

double Timer::getDeltaTime() { return _currTime - _lastTime; }

void Timer::saveTime() {
    _lastTime = _currTime;
    _currTime = glfwGetTime();
}
} // namespace mgr