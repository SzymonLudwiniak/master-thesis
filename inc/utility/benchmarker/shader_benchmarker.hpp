#include <map>
#include <string>
#include <fstream>

namespace mgr {
class ShaderBenchmarker {
  public:
    static std::string startMeasure(std::string query);
    static void stopMeasure(const std::string fullKey);
    static void readSSBOValueUint(std::string ssboName,
                                  const unsigned int ssbo);
    static void resultsToCsv();

  private:
    struct ShaderMeasure {
        unsigned int query = 0;
        uint64_t measurements = 0;
        unsigned int count = 0;
    };
    static std::map<std::string, ShaderMeasure> measurements;
    static std::map<std::string, unsigned int> ssboMeasuremets;
    static std::ofstream csvFile;
};
} // namespace mgr