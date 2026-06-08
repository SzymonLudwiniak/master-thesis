#include "benchmarker/shader_benchmarker.hpp"
#include "core/configuration/configuration.hpp"

#ifndef __glad_h_
#include <glad/glad.h>
#endif
#include <print>

namespace mgr {
std::map<std::string, ShaderBenchmarker::ShaderMeasure>
    ShaderBenchmarker::measurements = {};
std::map<std::string, unsigned int> ShaderBenchmarker::ssboMeasuremets = {};

std::ofstream ShaderBenchmarker::csvFile = {};

std::string ShaderBenchmarker::startMeasure(std::string query) {
    switch (Configuration::pipeline) {
    case Configuration::Pipeline::BRUTE_FORCE:
        query += "_PIPELINE_BRUTE_FORCE";
        break;
    case Configuration::Pipeline::NO_MERGE:
        query += "_PIPELINE_NO_MERGE";
        break;
    case Configuration::Pipeline::MERGER:
        query += "_PIPELINE_MERGER";
        break;
    }
    if (!measurements.contains(query)) {
        measurements.emplace(query, ShaderMeasure{});
        glGenQueries(1, &measurements[query].query);
    }
    glBeginQuery(GL_TIME_ELAPSED, measurements[query].query);
    return query;
}

void ShaderBenchmarker::stopMeasure(const std::string fullKey) {
    glEndQuery(GL_TIME_ELAPSED);

    int done;
    long measurement;
    glGetQueryObjecti64v(measurements[fullKey].query, GL_QUERY_RESULT,
                         &measurement);
    measurements[fullKey].measurements += measurement;
    measurements[fullKey].count++;
    // std::print("{}:Time Elapsed: {:.2}ms\n", query,
    //            measurements[query].measurements /
    //                float(measurements[query].count) / 1000000.0);
}

void ShaderBenchmarker::readSSBOValueUint(std::string ssboName,
                                          const unsigned int ssbo) {
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, ssbo);
    uint value;
    glGetBufferSubData(GL_SHADER_STORAGE_BUFFER, 0, sizeof(uint), &value);

    switch (Configuration::pipeline) {
    case Configuration::Pipeline::BRUTE_FORCE:
        ssboName += "_PIPELINE_BRUTE_FORCE";
        break;
    case Configuration::Pipeline::NO_MERGE:
        ssboName += "_PIPELINE_NO_MERGE";
        break;
    case Configuration::Pipeline::MERGER:
        ssboName += "_PIPELINE_MERGER";
        break;
    }
    ssboMeasuremets[ssboName] = value;
    // std::println("{}:{}", ssboName, value);
}

void ShaderBenchmarker::resultsToCsv() {
    std::string filename =
        "../results/shader_benchmark_results_" +
        std::to_string(Configuration::waterResolution.x) + "x" +
        std::to_string(Configuration::waterResolution.y) + ".csv";
    csvFile.open(filename.c_str());
    csvFile << "Query,Time_ms\n";
    for (auto [name, measurement] : measurements) {
        csvFile << name << ","
                << measurement.measurements / double(measurement.count) /
                       1000000.0
                << "\n";
    }
    csvFile.close();
    // panie dopomóż
    filename = "../results/shader_benchmark_results_ssbo_" +
               std::to_string(Configuration::waterResolution.x) + "x" +
               std::to_string(Configuration::waterResolution.y) + ".csv";
    ;
    csvFile.open(filename.c_str());
    csvFile << "SSBO,value\n";
    for (auto [name, measurement] : ssboMeasuremets) {
        csvFile << name << "," << measurement << "\n";
    }
    csvFile.close();
}
} // namespace mgr