#include "AltoIIDisks.hpp"

#include "acceptance/AltoAlanResources.hpp"

#include <filesystem>


std::string AltoIIDisks::folder() {
  return AltoAlanResources::folder() + "/restricted/contralto2/Disks";
}

std::string AltoIIDisks::path(const std::string& disk) {
  return folder() + "/" + disk;
}

bool AltoIIDisks::present(const std::string& disk) {
  return std::filesystem::is_regular_file(path(disk));
}

std::string AltoIIDisks::goodDiabloPath(const std::string& disk) {
  return AltoAlanResources::folder() + "/restricted/disks/diablo/good/" + disk;
}

bool AltoIIDisks::goodDiabloPresent(const std::string& disk) {
  return std::filesystem::is_regular_file(goodDiabloPath(disk));
}
