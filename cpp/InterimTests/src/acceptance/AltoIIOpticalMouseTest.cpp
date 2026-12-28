#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/IcarusUser.hpp"
#include "acceptance/InterimResources.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/ScreenArea.hpp"
#include "acceptance/ScreenPoint.hpp"
#include "demos/CommittedRuns.hpp"
#include "files/RunFolderFiles.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <filesystem>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_PACK      = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("optical-mouse.dsk");
static const long long   MIDDLE_CYCLES     = 700000000;
static const ScreenPoint SENSORS           = { 389, 232 };
static const ScreenPoint LYONS_CORNER      = { 505, 286 };
static const ScreenPoint LYONS_NAME        = { 437, 640 };
static const ScreenArea  O_OF_LYON         = { 260, 540, 70, 60 };
static const std::string PUPIL             = "#######";
static const int         FIRST_SENSOR_LEFT = 115;
static const int         SENSOR_ROW_TOP    = 521;
static const int         SENSOR_SPACING    = 96;
static const int         SENSOR_WIDTH      = 60;
static const int         STRIP_HEIGHT      = 8;
static const int         SENSORS_IN_A_ROW  = 4;

static std::string snapshotPath() {
  return InterimResources::folder() + "/restricted/snapshots/optical-mouse-chip.snapshot";
}

static Room opticalMouse() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("optical-mouse.json", runs.text("optical-mouse.json")));
}

static std::string stripOfSensor(CabledStation* alto, int column) {
  return alto->ink({ FIRST_SENSOR_LEFT + SENSOR_SPACING * column, SENSOR_ROW_TOP, SENSOR_WIDTH, STRIP_HEIGHT });
}

static bool isAll(char dot, const std::string& ink) {
  return ink.find_first_not_of(dot) == std::string::npos;
}

static void checkARowOfEqualSensors(CabledStation* alto) {
  const std::string first = stripOfSensor(alto, 0);
  CHECK_FALSE(isAll('.', first));
  for (int column = 1; column < SENSORS_IN_A_ROW; column++) {
    CHECK(stripOfSensor(alto, column) == first);
  }
}

static void checkTheEyeOfLyon(IcarusUser* user, CabledStation* alto) {
  user->lookAt(LYONS_CORNER);
  user->lookAt(LYONS_NAME);
  user->change(IcarusUser::BOT, "11");
  user->waitForTheDrawing();
  alto->writeScreen("optical-mouse-lyon.png");
  CHECK(alto->ink(O_OF_LYON).find(PUPIL) != std::string::npos);
}

TEST_CASE("Icarus, in the run optical-mouse.json, opens the chip of PARC's optical mouse, and shows its light sensors, equal in each row, and the eye in the O of LYON, as its help says; written to build/InterimTests/optical-mouse-*.png" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room    room = opticalMouse();
  CabledRoomRun roomRun(room);
  IcarusUser    user(&roomRun, &roomRun.station(0));
  user.openTheChip(room);
  user.change(IcarusUser::TOP, "3");
  user.change(IcarusUser::VIS_MAG, "5");
  user.change(IcarusUser::BOT, "8");
  user.lookAt(SENSORS);
  user.showItsParts();
  roomRun.station(0).writeScreen("optical-mouse-sensors.png");
  checkARowOfEqualSensors(&roomRun.station(0));
  checkTheEyeOfLyon(&user, &roomRun.station(0));
}

TEST_CASE("The run optical-mouse opened from its snapshot has the whole chip drawn, and Icarus goes to its light sensors and to the eye in the O of LYON, as the help of the snapshot says" * doctest::skip(!AltoIIPROMs::present() || !std::filesystem::exists(snapshotPath()) || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  CabledRoomRun roomRun(opticalMouse(), RoomSnapshot(snapshotPath()));
  IcarusUser    user(&roomRun, &roomRun.station(0));
  roomRun.station(0).writeScreen("optical-mouse-chip.png");
  user.change(IcarusUser::BOT, "8");
  roomRun.runFor(MIDDLE_CYCLES);
  user.lookAt(SENSORS);
  checkARowOfEqualSensors(&roomRun.station(0));
  checkTheEyeOfLyon(&user, &roomRun.station(0));
}

TEST_SUITE_END();
