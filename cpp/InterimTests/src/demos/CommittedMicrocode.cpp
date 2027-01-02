#include "CommittedMicrocode.hpp"

#include <filesystem>
#include <fstream>
#include <iterator>


static std::filesystem::path repository() {
  return std::filesystem::path(__FILE__).parent_path() / ".." / ".." / ".." / "..";
}

std::string CommittedMicrocode::source(const std::string& name) {
  std::ifstream file(repository() / "microcode" / name / (name + ".mu"));
  return std::string((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
}

std::string CommittedMicrocode::romFolder(const std::string& name) {
  return (repository() / "resources" / "roms" / name).string();
}
