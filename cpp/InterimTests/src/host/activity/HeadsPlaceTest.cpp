#include "doctest.h"

#include "activity/DiabloLights.hpp"
#include "activity/DiskActivity.hpp"
#include "activity/HeadsPlace.hpp"

#include <string>
#include <vector>


static const bool LOADED        = true;
static const bool EMPTY         = false;
static const int  NO_KWD_CYCLES = 0;

TEST_CASE("HeadsPlace says no pack for an empty drive and loaded for one whose heads have read no sector yet") {
  CHECK(HeadsPlace::of(DiabloLights(EMPTY, DiskActivity(), NO_KWD_CYCLES))  == std::vector<std::string>{ "no pack" });
  CHECK(HeadsPlace::of(DiabloLights(LOADED, DiskActivity(), NO_KWD_CYCLES)) == std::vector<std::string>{ "loaded" });
}

TEST_CASE("HeadsPlace says the cylinder, head and sector of the last word, each number as wide as a Diablo 44's largest") {
  DiskActivity near;
  DiskActivity far;
  near.readWord(4, 1, 3);
  far.readWord(405, 0, 11);
  CHECK(HeadsPlace::of(DiabloLights(LOADED, near, NO_KWD_CYCLES)) == std::vector<std::string>{ "cylinder \u2007\u20074", "head 1", "sector \u20073" });
  CHECK(HeadsPlace::of(DiabloLights(LOADED, far, NO_KWD_CYCLES))  == std::vector<std::string>{ "cylinder 405", "head 0", "sector 11" });
}
