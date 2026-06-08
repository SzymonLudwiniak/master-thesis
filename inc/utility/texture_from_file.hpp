#pragma once

#include <string>

namespace mgr {
unsigned int textureFromFile(const std::string &path,
                             const std::string &directory, bool gamma = false);
} // namespace mgr