#include "AltoIIPROMs.hpp"

#include "acceptance/AltoAlanResources.hpp"

#include <filesystem>


std::string AltoIIPROMs::folder() {
  return AltoAlanResources::folder() + "/restricted/contralto2/ROM/AltoII";
}

std::string AltoIIPROMs::dispatchFolder() {
  return AltoAlanResources::folder() + "/restricted/contralto2/ROM";
}

bool AltoIIPROMs::present() {
  const char* const proms[] = {"U55", "U64", "U65", "U63", "U53", "U60", "U61", "U62", "C0", "C1", "C2", "C3"};
  for (const char* prom : proms) {
    if (!std::filesystem::is_regular_file(std::filesystem::path(folder()) / prom)) {
      return false;
    }
  }
  const char* const dispatchPROMs[] = {"ACSOURCE.NEW", "ACSOURCE.OLD"};
  for (const char* prom : dispatchPROMs) {
    if (!std::filesystem::is_regular_file(std::filesystem::path(dispatchFolder()) / prom)) {
      return false;
    }
  }
  return true;
}
