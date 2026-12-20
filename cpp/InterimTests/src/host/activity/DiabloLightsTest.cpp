#include "doctest.h"

#include "activity/DiabloLights.hpp"
#include "activity/DiskActivity.hpp"


static const bool LOADED          = true;
static const bool EMPTY           = false;
static const int  NO_KWD_CYCLES   = 0;
static const int  SOME_KWD_CYCLES = 4233;
static const int  CYLINDER        = 37;
static const int  HEAD            = 1;
static const int  SECTOR          = 5;

static DiskActivity spinningUnderTheHeads() {
  DiskActivity activity;
  activity.readWord(CYLINDER, HEAD, SECTOR);
  return activity;
}

TEST_CASE("DiabloLights shows no light for a drive with no pack") {
  const DiabloLights lights(EMPTY, DiskActivity(), NO_KWD_CYCLES);
  CHECK(!lights.isLoaded());
  CHECK(!lights.isReading());
  CHECK(!lights.isWriting());
  CHECK(!lights.isSeeking());
}

TEST_CASE("DiabloLights shows no read for a drive whose sectors only pass under the heads: the drive reads every sector from its pack, the disk word task takes none") {
  const DiabloLights lights(LOADED, spinningUnderTheHeads(), NO_KWD_CYCLES);
  CHECK(lights.isLoaded());
  CHECK(!lights.isReading());
}

TEST_CASE("DiabloLights shows a read when the drive's sectors pass under the heads and the disk word task runs, and the drive writes nothing") {
  const DiabloLights lights(LOADED, spinningUnderTheHeads(), SOME_KWD_CYCLES);
  CHECK(lights.isReading());
  CHECK(!lights.isWriting());
}

TEST_CASE("DiabloLights shows a write, and no read, when the drive writes a word to its pack") {
  DiskActivity activity = spinningUnderTheHeads();
  activity.wroteWord(CYLINDER, HEAD, SECTOR);
  const DiabloLights lights(LOADED, activity, SOME_KWD_CYCLES);
  CHECK(lights.isWriting());
  CHECK(!lights.isReading());
}

TEST_CASE("DiabloLights shows a seek when the heads changed cylinder") {
  DiskActivity activity = spinningUnderTheHeads();
  CHECK(!DiabloLights(LOADED, activity, NO_KWD_CYCLES).isSeeking());
  activity.readWord(CYLINDER + 1, HEAD, SECTOR);
  CHECK(DiabloLights(LOADED, activity, NO_KWD_CYCLES).isSeeking());
}

TEST_CASE("DiabloLights tells the cylinder, head and sector under the heads") {
  const DiabloLights lights(LOADED, spinningUnderTheHeads(), NO_KWD_CYCLES);
  CHECK(lights.cylinder() == CYLINDER);
  CHECK(lights.head() == HEAD);
  CHECK(lights.sector() == SECTOR);
}
