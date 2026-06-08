#pragma once

#include <fstream>

namespace mgr {
class Benchmarker {
  public:
    Benchmarker(int maxIterations, float warmupDuration, float measureDuration);

    void startBenchmark();
    void updateBenchmark(double deltaTime);
    bool isFinished() const;

  private:
    enum class State { IDLE, WARMUP, MEASURE, DONE };

    State _currentState;

    double _stateTimer;
    double _accumulatedTime;
    unsigned int _frameCount;

    int _iteration;
    const int MAX_ITERATIONS;
    const float WARMUP_DURATION;
    const float MEASURE_DURATION;

    int _useNewPipelineCounter;

    std::ofstream csvFile;
    std::string _currentPipeline;
};
} // namespace mgr