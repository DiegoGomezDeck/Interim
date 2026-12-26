#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/InterimResources.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/ScreenArea.hpp"
#include "acceptance/ScreenPoint.hpp"
#include "demos/CommittedRuns.hpp"
#include "demos/WebRooms.hpp"
#include "files/RunFolderFiles.hpp"
#include "input/AltoKey.hpp"
#include "input/MouseButton.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <filesystem>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_PACK      = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("optical-mouse.dsk");
static const long long   BOOT_CYCLES       = 90000000;
static const long long   START_CYCLES      = 260000000;
static const long long   CLICK_CYCLES      = 4000000;
static const long long   MENU_CYCLES       = 60000000;
static const long long   READ_CYCLES       = 700000000;
static const long long   DRAWING_CYCLES    = 400000000;
static const long long   MIDDLE_CYCLES     = 700000000;
static const ScreenPoint GET_DRAWING       = { 53, 57 };
static const ScreenPoint SYMBOLS           = { 38, 162 };
static const ScreenPoint VISIBLE           = { 37, 163 };
static const ScreenPoint OUTLINES_OFF      = { 50, 142 };
static const ScreenPoint TOP               = { 160, 303 };
static const ScreenPoint BOT               = { 230, 303 };
static const ScreenPoint VIS_MAG           = { 430, 303 };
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

static void click(CabledRoomRun* roomRun, MouseButton button, const ScreenPoint& point) {
  CabledStation& alto = roomRun->station(0);
  alto.moveMouseTo(point);
  roomRun->runFor(CLICK_CYCLES);
  alto.press(button);
  roomRun->runFor(CLICK_CYCLES);
  alto.release(button);
  roomRun->runFor(CLICK_CYCLES);
}

static void strikeESC(CabledRoomRun* roomRun) {
  InputPacer* const keyboard = roomRun->station(0).session()->input()->pacer();
  keyboard->keyDown(AltoKey::ESC);
  roomRun->runFor(CLICK_CYCLES);
  keyboard->keyUp(AltoKey::ESC);
  roomRun->runFor(MENU_CYCLES);
}

static void choose(CabledRoomRun* roomRun, const ScreenPoint& command) {
  click(roomRun, MouseButton::RED, command);
  strikeESC(roomRun);
}

static void change(CabledRoomRun* roomRun, const ScreenPoint& number, const std::string& value) {
  click(roomRun, MouseButton::RED, number);
  roomRun->station(0).type(value);
  roomRun->runFor(CLICK_CYCLES);
  strikeESC(roomRun);
}

static void lookAt(CabledRoomRun* roomRun, const ScreenPoint& point) {
  InputPacer* const keyboard = roomRun->station(0).session()->input()->pacer();
  keyboard->keyDown(AltoKey::SPACE);
  roomRun->runFor(CLICK_CYCLES);
  click(roomRun, MouseButton::BLUE, point);
  keyboard->keyUp(AltoKey::SPACE);
  roomRun->runFor(DRAWING_CYCLES);
}

static void openTheChip(CabledRoomRun* roomRun, const Room& room) {
  roomRun->runFor(BOOT_CYCLES);
  roomRun->station(0).type(WebRooms::typedBy(room.machine(0), "Icarus"));
  roomRun->runFor(MENU_CYCLES);
  roomRun->station(0).type("\r");
  roomRun->runFor(START_CYCLES);
  choose(roomRun, GET_DRAWING);
  roomRun->station(0).type(WebRooms::typedBy(room.machine(0), "The chip"));
  roomRun->runFor(READ_CYCLES);
}

static void showItsParts(CabledRoomRun* roomRun) {
  choose(roomRun, SYMBOLS);
  choose(roomRun, VISIBLE);
  strikeESC(roomRun);
  choose(roomRun, OUTLINES_OFF);
  roomRun->runFor(DRAWING_CYCLES);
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

static void checkTheEyeOfLyon(CabledRoomRun* roomRun) {
  lookAt(roomRun, LYONS_CORNER);
  lookAt(roomRun, LYONS_NAME);
  change(roomRun, BOT, "11");
  roomRun->runFor(DRAWING_CYCLES);
  roomRun->station(0).writeScreen("optical-mouse-lyon.png");
  CHECK(roomRun->station(0).ink(O_OF_LYON).find(PUPIL) != std::string::npos);
}

TEST_CASE("Icarus, in the run optical-mouse.json, opens the chip of PARC's optical mouse, and shows its light sensors, equal in each row, and the eye in the O of LYON, as its help says; written to build/InterimTests/optical-mouse-*.png" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room    room = opticalMouse();
  CabledRoomRun roomRun(room);
  openTheChip(&roomRun, room);
  change(&roomRun, TOP, "3");
  change(&roomRun, VIS_MAG, "5");
  change(&roomRun, BOT, "8");
  lookAt(&roomRun, SENSORS);
  showItsParts(&roomRun);
  roomRun.station(0).writeScreen("optical-mouse-sensors.png");
  checkARowOfEqualSensors(&roomRun.station(0));
  checkTheEyeOfLyon(&roomRun);
}

TEST_CASE("The run optical-mouse opened from its snapshot has the whole chip drawn, and Icarus goes to its light sensors and to the eye in the O of LYON, as the help of the snapshot says" * doctest::skip(!AltoIIPROMs::present() || !std::filesystem::exists(snapshotPath()) || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  CabledRoomRun roomRun(opticalMouse(), RoomSnapshot(snapshotPath()));
  roomRun.station(0).writeScreen("optical-mouse-chip.png");
  change(&roomRun, BOT, "8");
  roomRun.runFor(MIDDLE_CYCLES);
  lookAt(&roomRun, SENSORS);
  checkARowOfEqualSensors(&roomRun.station(0));
  checkTheEyeOfLyon(&roomRun);
}

TEST_SUITE_END();
