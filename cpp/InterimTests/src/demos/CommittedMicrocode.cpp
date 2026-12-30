#include "CommittedMicrocode.hpp"

#include <filesystem>
#include <fstream>
#include <iterator>


static std::filesystem::path repository() {
  return std::filesystem::path(__FILE__).parent_path() / ".." / ".." / ".." / "..";
}

std::string CommittedMicrocode::sieveSource() {
  std::ifstream file(repository() / "microcode" / "sieve" / "sieve.mu");
  return std::string((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
}

std::string CommittedMicrocode::sieveROMFolder() {
  return (repository() / "resources" / "roms" / "sieve").string();
}
