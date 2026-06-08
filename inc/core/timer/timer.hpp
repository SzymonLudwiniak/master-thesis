#pragma once

namespace mgr {
class Timer {
  public:
    Timer();
    double getTime();
    double getDeltaTime();
    void saveTime();

  private:
    double _lastTime;
    double _currTime;
};
} // namespace mgr