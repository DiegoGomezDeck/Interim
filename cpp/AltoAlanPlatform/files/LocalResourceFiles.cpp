#include "LocalResourceFiles.hpp"

#include <filesystem>
#include <system_error>


bool LocalResourceFiles::exists(const std::string& path) const {
  std::error_code unreachable;
  return std::filesystem::is_regular_file(path, unreachable);
}
