#include "AltoIIDisks.hpp"

#include "acceptance/InterimResources.hpp"

#include <filesystem>


std::string AltoIIDisks::folder() {
  return InterimResources::folder() + "/restricted/contralto2/Disks";
}

std::string AltoIIDisks::path(const std::string& disk) {
  return folder() + "/" + disk;
}

bool AltoIIDisks::present(const std::string& disk) {
  return std::filesystem::is_regular_file(path(disk));
}

std::string AltoIIDisks::goodDiabloPath(const std::string& disk) {
  return InterimResources::folder() + "/restricted/disks/diablo/good/" + disk;
}

bool AltoIIDisks::goodDiabloPresent(const std::string& disk) {
  return std::filesystem::is_regular_file(goodDiabloPath(disk));
}

std::string AltoIIDisks::builtDiabloPath(const std::string& disk) {
  return InterimResources::folder() + "/restricted/disks/diablo/" + disk;
}

bool AltoIIDisks::builtDiabloPresent(const std::string& disk) {
  return std::filesystem::is_regular_file(builtDiabloPath(disk));
}

std::string AltoIIDisks::tridentPath(const std::string& disk) {
  return InterimResources::folder() + "/restricted/disks/trident/" + disk;
}

bool AltoIIDisks::tridentPresent(const std::string& disk) {
  return std::filesystem::is_regular_file(tridentPath(disk));
}
