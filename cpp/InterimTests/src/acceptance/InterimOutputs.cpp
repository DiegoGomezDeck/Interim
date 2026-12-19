#include "InterimOutputs.hpp"

#include <filesystem>


std::string InterimOutputs::folder() {
  const std::filesystem::path folder = std::filesystem::path(__FILE__).parent_path() / ".." / ".." / ".." / ".." / "build" / "InterimTests";
  std::filesystem::create_directories(folder);
  return folder.lexically_normal().string();
}

std::string InterimOutputs::path(const std::string& file) {
  return folder() + "/" + file;
}
