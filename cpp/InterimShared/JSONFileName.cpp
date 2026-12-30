#include "JSONFileName.hpp"

#include "TextPrefix.hpp"


const std::string JSONFileName::SUFFIX = ".json";

std::string JSONFileName::nameOf(const std::string& file) {
  return TextPrefix::upTo(file, file.rfind(SUFFIX));
}

std::string JSONFileName::fileOf(const std::string& name) {
  return name + SUFFIX;
}
