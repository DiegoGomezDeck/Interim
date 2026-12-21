#include "JSONFileName.hpp"


const std::string JSONFileName::SUFFIX = ".json";

std::string JSONFileName::nameOf(const std::string& file) {
  const size_t suffix = file.rfind(SUFFIX);
  return suffix == std::string::npos ? file : file.substr(0, suffix);
}

std::string JSONFileName::fileOf(const std::string& name) {
  return name + SUFFIX;
}
