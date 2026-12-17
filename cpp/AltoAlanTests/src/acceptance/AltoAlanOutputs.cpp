#include "AltoAlanOutputs.hpp"

#include <filesystem>


std::string AltoAlanOutputs::folder() {
  const std::filesystem::path folder = std::filesystem::path(__FILE__).parent_path() / ".." / ".." / ".." / ".." / "build" / "AltoAlanTests";
  std::filesystem::create_directories(folder);
  return folder.lexically_normal().string();
}

std::string AltoAlanOutputs::path(const std::string& file) {
  return folder() + "/" + file;
}
