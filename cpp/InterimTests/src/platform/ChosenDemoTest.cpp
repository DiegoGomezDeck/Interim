#include "doctest.h"

#include "fakes/AltoIIPROMImagesFake.hpp"
#include "fakes/MillisClockFake.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "SetupSetting.hpp"
#include "SetupValues.hpp"
#include "running/ConsoleSessionHost.hpp"
#include "running/RunSession.hpp"
#include "snapshots/ChosenDemo.hpp"
#include "snapshots/RoomFile.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>


static const RoomFile TODAY("runs/paint.json", R"json({"name": "Paint today", "entry": "paint-story", "drive0": null})json");
static const RoomFile SAVED("runs/draw.json", R"json({"name": "Paint as it was", "entry": "old-story", "drive0": null})json");

static RoomSnapshot snapshotWithNoRoom() {
  const PROMImagesFake proms = AltoIIPROMImagesFake::running();
  std::ostringstream   out;
  MillisClockFake      clock;
  ConsoleSessionHost   host(&clock, out);
  const RunSession     session(SAVED.room().machine(0).run(), &proms, "resources/restricted", &host);
  return RoomSnapshot(std::vector<MachineSnapshot>{ session.snapshot() });
}

TEST_CASE("ChosenDemo is the room of its file, and its story") {
  const ChosenDemo chosen(TODAY, TODAY.room());
  CHECK(chosen.name() == "runs/paint.json");
  CHECK(chosen.file().json() == TODAY.json());
  CHECK(chosen.room().name() == "Paint today");
  CHECK(chosen.room().entry() == "paint-story");
}

TEST_CASE("ChosenDemo opened with a snapshot is the room it carries, with the name and the story the demo has today") {
  const ChosenDemo opened = ChosenDemo(TODAY, TODAY.room()).openedWith(snapshotWithNoRoom().withRoomFile(SAVED));
  CHECK(opened.name() == "runs/paint.json");
  CHECK(opened.file().json() == SAVED.json());
  CHECK(opened.room().name() == "Paint as it was");
  CHECK(opened.room().entry() == "paint-story");
}

TEST_CASE("ChosenDemo opened with a snapshot that carries no room stays as it is today") {
  const ChosenDemo opened = ChosenDemo(TODAY, TODAY.room()).openedWith(snapshotWithNoRoom());
  CHECK(opened.file().json() == TODAY.json());
  CHECK(opened.room().name() == "Paint today");
}

TEST_CASE("ChosenDemo carried by a snapshot is the demo it was saved in, its story too, and there is none in a snapshot without its room") {
  const ChosenDemo carried = ChosenDemo::carriedBy(snapshotWithNoRoom().withRoomFile(SAVED));
  CHECK(carried.name() == "runs/draw.json");
  CHECK(carried.file().json() == SAVED.json());
  CHECK(carried.room().name() == "Paint as it was");
  CHECK(carried.room().entry() == "old-story");
  CHECK_THROWS_AS(ChosenDemo::carriedBy(snapshotWithNoRoom()), std::runtime_error);
}

TEST_CASE("ChosenDemo opened with a snapshot proposes the setup that travels in it, and the rest of its room stays as it was saved") {
  const SetupValues setup  = SetupValues().withSwitch(SetupSetting::HARDWARE_SOUND, false);
  const ChosenDemo  opened = ChosenDemo(TODAY, TODAY.room()).openedWith(snapshotWithNoRoom().withRoomFile(SAVED.withSetup(setup)));
  CHECK(opened.room().setup().areThoseOf(setup));
  CHECK(opened.room().name() == "Paint as it was");
  CHECK(SAVED.withSetup(setup).demo() == SAVED.demo());
}
