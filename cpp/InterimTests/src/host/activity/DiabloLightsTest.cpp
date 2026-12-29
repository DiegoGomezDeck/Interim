#include "doctest.h"

#include "fakes/DiabloLightsRig.hpp"


static const int CYLINDER = 37;
static const int HEAD     = 1;
static const int SECTOR   = 5;

TEST_CASE("DiabloLights shows no light for a drive with no pack") {
  const DiabloLightsRig drive;
  CHECK(!drive.lights.isLoaded());
  CHECK(!drive.lights.isReading());
  CHECK(!drive.lights.isWriting());
  CHECK(!drive.lights.isSeeking());
}

TEST_CASE("DiabloLights shows no read for a drive whose sectors only pass under the heads: the drive reads every sector from its pack, the disk word task takes none") {
  DiabloLightsRig drive;
  drive.lights.load();
  drive.disk.readWord(CYLINDER, HEAD, SECTOR);
  CHECK(drive.lights.isLoaded());
  CHECK(!drive.lights.isReading());
}

TEST_CASE("DiabloLights shows a read when the drive's sectors pass under the heads and the disk word task runs, and the drive writes nothing") {
  DiabloLightsRig drive;
  drive.disk.readWord(CYLINDER, HEAD, SECTOR);
  drive.runDiskWordTask();
  CHECK(drive.lights.isReading());
  CHECK(!drive.lights.isWriting());
}

TEST_CASE("DiabloLights shows a write, and no read, when the drive writes a word to its pack") {
  DiabloLightsRig drive;
  drive.disk.readWord(CYLINDER, HEAD, SECTOR);
  drive.disk.wroteWord(CYLINDER, HEAD, SECTOR);
  drive.runDiskWordTask();
  CHECK(drive.lights.isWriting());
  CHECK(!drive.lights.isReading());
}

TEST_CASE("DiabloLights shows a seek when the heads changed cylinder") {
  DiabloLightsRig drive;
  drive.disk.readWord(CYLINDER, HEAD, SECTOR);
  CHECK(!drive.lights.isSeeking());
  drive.disk.readWord(CYLINDER + 1, HEAD, SECTOR);
  CHECK(drive.lights.isSeeking());
}

TEST_CASE("DiabloLights tells the cylinder, head and sector under the heads") {
  DiabloLightsRig drive;
  drive.disk.readWord(CYLINDER, HEAD, SECTOR);
  CHECK(drive.lights.cylinder() == CYLINDER);
  CHECK(drive.lights.head() == HEAD);
  CHECK(drive.lights.sector() == SECTOR);
}
