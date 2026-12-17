#include "AltoIIPROMs.hpp"

#include <cstdlib>
#include <filesystem>


static std::string resourcesFolder() {
  const char* overridden = std::getenv("ALTOALAN_RESOURCES");
  if (overridden != nullptr) {
    return overridden;
  }
  return (std::filesystem::path(__FILE__).parent_path() / ".." / ".." / ".." / ".." / "resources").string();
}

std::string AltoIIPROMs::folder() {
  return resourcesFolder() + "/restricted/contralto2/ROM/AltoII";
}

bool AltoIIPROMs::present() {
  const char* const proms[] = {"U55", "U64", "U65", "U63", "U53", "U60", "U61", "U62", "C0", "C1", "C2", "C3"};
  for (const char* prom : proms) {
    if (!std::filesystem::is_regular_file(std::filesystem::path(folder()) / prom)) {
      return false;
    }
  }
  return true;
}
