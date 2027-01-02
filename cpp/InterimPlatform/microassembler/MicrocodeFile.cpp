#include "MicrocodeFile.hpp"

#include <fstream>
#include <iterator>
#include <stdexcept>


std::string MicrocodeFile::read(const std::string& path) {
  std::ifstream file(path);
  if (!file) {
    throw std::runtime_error("no microcode source " + path);
  }
  return std::string((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
}
