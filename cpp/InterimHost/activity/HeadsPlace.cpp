#include "HeadsPlace.hpp"

#include "activity/DiskActivity.hpp"
#include "activity/RightAlignedDigits.hpp"


std::vector<std::string> HeadsPlace::of(const DiabloLights& lights) {
  if (!lights.isLoaded()) {
    return { "no pack" };
  }
  if (lights.cylinder() == DiskActivity::UNKNOWN) {
    return { "loaded" };
  }
  return { "cylinder " + RightAlignedDigits::of(std::to_string(lights.cylinder()), CYLINDER_DIGITS),
           "head " + std::to_string(lights.head()),
           "sector " + RightAlignedDigits::of(std::to_string(lights.sector()), SECTOR_DIGITS) };
}
