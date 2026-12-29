#include "doctest.h"

#include "activity/HeadsPlace.hpp"
#include "fakes/DiabloLightsRig.hpp"

#include <string>
#include <vector>


TEST_CASE("HeadsPlace says no pack for an empty drive and loaded for one whose heads have read no sector yet") {
  DiabloLightsRig drive;
  CHECK(HeadsPlace::of(drive.lights) == std::vector<std::string>{ "no pack" });
  drive.lights.load();
  CHECK(HeadsPlace::of(drive.lights) == std::vector<std::string>{ "loaded" });
}

TEST_CASE("HeadsPlace says the cylinder, head and sector of the last word, each number as wide as a Diablo 44's largest") {
  DiabloLightsRig drive;
  drive.lights.load();
  drive.disk.readWord(4, 1, 3);
  CHECK(HeadsPlace::of(drive.lights) == std::vector<std::string>{ "cylinder \u2007\u20074", "head 1", "sector \u20073" });
  drive.disk.readWord(405, 0, 11);
  CHECK(HeadsPlace::of(drive.lights) == std::vector<std::string>{ "cylinder 405", "head 0", "sector 11" });
}
