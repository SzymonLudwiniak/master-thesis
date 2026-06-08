#include <iostream>

#include "benchmarker/benchmarker.hpp"
#include "core/configuration/configuration.hpp"

namespace mgr {
Benchmarker::Benchmarker(int maxIterations, float warmupDuration,
                         float measureDuration)
    : MAX_ITERATIONS(maxIterations), WARMUP_DURATION(warmupDuration),
      MEASURE_DURATION(measureDuration) {
    _currentState = State::IDLE;
    _stateTimer = 0.0f;
    _accumulatedTime = 0.0f;
    _iteration = 0;

    std::string fileName =
        "../results/benchmark_results_cellSize_" +
        std::to_string(Configuration::waterResolution.x) + "x" +
        std::to_string(Configuration::waterResolution.y) + ".csv";
    csvFile.open(fileName);
    csvFile << "Iteration,Pipeline,Avg_fps, Avg_frameTime_ms\n";
}

void Benchmarker::startBenchmark() {
    std::cout << "[Benchmark] STARTING\n";
    _currentState = State::WARMUP;
    _useNewPipelineCounter = 0;
    Configuration::pipeline = Configuration::Pipeline::NO_MERGE;
}

void Benchmarker::updateBenchmark(double deltaTime) {
    if (_currentState == State::IDLE || _currentState == State::DONE)
        return;

    _stateTimer += deltaTime;

    if (_currentState == State::WARMUP) {
        if (_stateTimer < WARMUP_DURATION) {
            return;
        }
        _currentState = State::MEASURE;
        _stateTimer = 0.0f;
        _frameCount = 0;
        _accumulatedTime = 0.0f;

        switch (Configuration::pipeline) {
        case Configuration::Pipeline::BRUTE_FORCE:
            _currentPipeline = "BRUTE_FORCE_PIPELINE";
            break;
        case Configuration::Pipeline::NO_MERGE:
            _currentPipeline = "NO_MERGE_PIPELINE";
            break;
        case Configuration::Pipeline::MERGER:
            _currentPipeline = "MERGER_PIPELINE";
            break;
        }
        std::cout << "[Benchmark] starting measurement for: "
                  << _currentPipeline << "\n";

    } else if (_currentState == State::MEASURE) {
        _frameCount++;
        _accumulatedTime += deltaTime;

        if (_stateTimer < MEASURE_DURATION) {
            return;
        }
        float avgFrameTime = (_accumulatedTime / _frameCount) * 1000.0f;
        float avgFps = _frameCount / _accumulatedTime;

        switch (Configuration::pipeline) {
        case Configuration::Pipeline::BRUTE_FORCE:
            _currentPipeline = "BRUTE_FORCE_PIPELINE";
            break;
        case Configuration::Pipeline::NO_MERGE:
            _currentPipeline = "NO_MERGE_PIPELINE";
            break;
        case Configuration::Pipeline::MERGER:
            _currentPipeline = "MERGER_PIPELINE";
            break;
        }

        csvFile << _iteration << "," << _currentPipeline << "," << avgFps << ","
                << avgFrameTime << "\n";

        // if (_useNewPipelineCounter < 2) {
        if (_useNewPipelineCounter < 1) {
            _useNewPipelineCounter++;
        } else {
            _useNewPipelineCounter = 0;
            _iteration++;
        }

        switch (Configuration::pipeline) {
        case Configuration::Pipeline::BRUTE_FORCE:
            Configuration::pipeline = Configuration::Pipeline::NO_MERGE;
            break;
        case Configuration::Pipeline::NO_MERGE:
            Configuration::pipeline = Configuration::Pipeline::MERGER;
            break;
        case Configuration::Pipeline::MERGER:
            // Configuration::pipeline = Configuration::Pipeline::BRUTE_FORCE;
            Configuration::pipeline = Configuration::Pipeline::NO_MERGE;
            break;
        }

        if (_iteration >= MAX_ITERATIONS) {
            _currentState = State::DONE;
            csvFile.close();
            std::cout << "[Benchmark] DONE\n";
        } else {
            _currentState = State::WARMUP;
            _stateTimer = 0.0f;
            std::cout << "[Benchmark] Iteration " << _iteration
                      << " starting pipeline: " << _currentPipeline << "\n";
        }
    }
}

bool Benchmarker::isFinished() const { return _currentState == State::DONE; }
} // namespace mgr