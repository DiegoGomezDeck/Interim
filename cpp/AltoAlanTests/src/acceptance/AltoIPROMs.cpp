#include "AltoIPROMs.hpp"

#include "acceptance/AltoAlanResources.hpp"
#include "cpu/AltoIConstantPROMs.hpp"
#include "cpu/AltoIMicrocodePROMs.hpp"

#include <filesystem>


std::string AltoIPROMs::folder() {
  return AltoAlanResources::folder() + "/restricted/contralto2/ROM/AltoI";
}

bool AltoIPROMs::present() {
  const AltoIMicrocodePROMs microcodePROMs;
  const AltoIConstantPROMs  constantPROMs;
  const int                 constantPROMCount = 4;
  for (int prom = 0; prom < microcodePROMs.proms(); prom++) {
    if (!std::filesystem::is_regular_file(std::filesystem::path(folder()) / microcodePROMs.prom(prom))) {
      return false;
    }
  }
  for (int prom = 0; prom < constantPROMCount; prom++) {
    if (!std::filesystem::is_regular_file(std::filesystem::path(folder()) / constantPROMs.prom(prom))) {
      return false;
    }
  }
  return true;
}
