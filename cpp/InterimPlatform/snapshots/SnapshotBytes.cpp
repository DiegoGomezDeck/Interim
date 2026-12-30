#include "SnapshotBytes.hpp"

#include <fstream>
#include <iterator>
#include <stdexcept>


std::vector<unsigned char> SnapshotBytes::readFrom(const std::string& path) {
  std::ifstream file(path, std::ios::binary);
  if (!file) {
    throw std::runtime_error("no snapshot file " + path);
  }
  return std::vector<unsigned char>((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
}

void SnapshotBytes::writeTo(const std::string& path, const std::vector<unsigned char>& bytes) {
  std::ofstream file(path, std::ios::binary);
  file.write((const char*) bytes.data(), (std::streamsize) bytes.size());
  file.close();
  if (!file) {
    throw std::runtime_error("cannot write the snapshot " + path);
  }
}
