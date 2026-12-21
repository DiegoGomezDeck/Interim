#include "doctest.h"

#include "activity/DiskActivity.hpp"
#include "activity/TridentLights.hpp"


static const bool LOADED   = true;
static const bool EMPTY    = false;
static const int  CYLINDER = 614;
static const int  HEAD     = 4;
static const int  SECTOR   = 7;

TEST_CASE("TridentLights shows no light for a Trident drive with no pack") {
  const TridentLights lights(EMPTY, DiskActivity());
  CHECK_FALSE(lights.isLoaded());
  CHECK_FALSE(lights.isReading());
  CHECK_FALSE(lights.isWriting());
}

TEST_CASE("TridentLights shows a read for a Trident drive the controller read a word from in the frame, as it reads the pack only while it transfers") {
  DiskActivity activity;
  activity.readWord(CYLINDER, HEAD, SECTOR);
  const TridentLights lights(LOADED, activity);
  CHECK(lights.isLoaded());
  CHECK(lights.isReading());
  CHECK_FALSE(lights.isWriting());
}

TEST_CASE("TridentLights shows a write, and no read, for a Trident drive the controller wrote a word to in the frame, though it read the header and label before the data") {
  DiskActivity activity;
  activity.readWord(CYLINDER, HEAD, SECTOR);
  activity.wroteWord(CYLINDER, HEAD, SECTOR);
  const TridentLights lights(LOADED, activity);
  CHECK(lights.isWriting());
  CHECK_FALSE(lights.isReading());
}
