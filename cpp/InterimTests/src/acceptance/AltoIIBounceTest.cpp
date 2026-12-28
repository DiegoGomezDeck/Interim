#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoFonts.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/ScreenPoint.hpp"
#include "demos/CommittedRuns.hpp"
#include "demos/WebRooms.hpp"
#include "files/RunFolderFiles.hpp"
#include "input/AltoKey.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_PACK           = !AltoIIPROMs::present() || !AltoFonts::present() || !AltoIIDisks::builtDiabloPresent("bounce.dsk");
static const long long   MAX_CYCLES             = 300000000;
static const long long   PAUSE_CYCLES           = 10000000;
static const long long   PRESS_CYCLES           = 1200000;
static const long long   CYCLES_BETWEEN_PRESSES = 822000;
static const long long   SHOVE_CYCLES           = 1000000;
static const long long   ROUND_TRIP_CYCLES      = 10000000;
static const long long   FEW_FIELDS_CYCLES      = 300000;
static const int         CURSORX                = 0426;
static const int         CURSORY                = 0427;
static const std::string AT_THE_CORNER          = "Cursor XY      0     0";

static Room bounce() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("bounce.json", runs.text("bounce.json")));
}

static ALFont executiveFont() {
  return ALFontFile::read(AltoFonts::gacha12VeryThin());
}

static void start(CabledRoomRun* roomRun) {
  CabledStation& alto = roomRun->station(0);
  roomRun->runUntilShown(&alto, executiveFont(), "Alto Executive/", MAX_CYCLES);
  roomRun->runFor(PAUSE_CYCLES);
  alto.type(WebRooms::typedBy(bounce().machine(0), "Start BOUNCE"));
  roomRun->runUntilShown(&alto, executiveFont(), AT_THE_CORNER, MAX_CYCLES);
}

static int wordAt(CabledRoomRun* roomRun, int address) {
  return roomRun->station(0).session()->machine()->mainMemory().read(address, Task::EMULATOR, false);
}

static ScreenPoint ball(CabledRoomRun* roomRun) {
  return { wordAt(roomRun, CURSORX), wordAt(roomRun, CURSORY) };
}

static void shove(CabledRoomRun* roomRun, int dx, int dy) {
  roomRun->station(0).session()->input()->mouseMoved(dx, dy);
  roomRun->runFor(SHOVE_CYCLES);
}

static void pressShiftSWAT(CabledRoomRun* roomRun) {
  InputPacer* keys = roomRun->station(0).session()->input()->pacer();
  keys->keyDown(AltoKey::SHIFT_LEFT);
  keys->keyDown(AltoKey::BLANK_BOTTOM);
  roomRun->runFor(PRESS_CYCLES);
  keys->keyUp(AltoKey::BLANK_BOTTOM);
  keys->keyUp(AltoKey::SHIFT_LEFT);
}

TEST_CASE("BOUNCE, in the run bounce.json, sends the ball where each shove of the mouse says, until the ball is back in its corner, as its help says" * doctest::skip(WITHOUT_PACK)) {
  CabledRoomRun roomRun(bounce());
  start(&roomRun);
  CHECK(ball(&roomRun).x == 0);
  CHECK(ball(&roomRun).y == 0);
  shove(&roomRun, 40, 0);
  CHECK(ball(&roomRun).x > 0);
  CHECK(ball(&roomRun).y == 0);
  roomRun.runFor(ROUND_TRIP_CYCLES);
  CHECK(ball(&roomRun).x == 0);
  CHECK(ball(&roomRun).y == 0);
  shove(&roomRun, 40, 30);
  const ScreenPoint shoved = ball(&roomRun);
  CHECK(shoved.x > 0);
  CHECK(shoved.y > 0);
  roomRun.station(0).writeScreen("bounce.png");
  roomRun.runFor(SHOVE_CYCLES);
  const ScreenPoint later = ball(&roomRun);
  CHECK(later.x > shoved.x);
  CHECK(later.y > shoved.y);
  shove(&roomRun, -80, 0);
  const ScreenPoint turned = ball(&roomRun);
  roomRun.runFor(FEW_FIELDS_CYCLES);
  CHECK(ball(&roomRun).x < turned.x);
  CHECK(ball(&roomRun).y > turned.y);
}

static void shoveAndEnd(CabledRoomRun* roomRun, long long cyclesOfTheBall) {
  CabledStation& alto = roomRun->station(0);
  roomRun->runFor(PAUSE_CYCLES);
  alto.type(WebRooms::typedBy(bounce().machine(0), "Start BOUNCE"));
  roomRun->runUntilShown(&alto, executiveFont(), AT_THE_CORNER, MAX_CYCLES);
  shove(roomRun, 23, 17);
  roomRun->runFor(cyclesOfTheBall);
  pressShiftSWAT(roomRun);
  roomRun->runUntilShown(&alto, executiveFont(), "Alto Executive/", MAX_CYCLES);
}

TEST_CASE("BOUNCE, in the run bounce.json, ends with a short press of Shift and SWAT wherever its processes are, and its program shows on the screen, as its help says" * doctest::skip(WITHOUT_PACK)) {
  CabledRoomRun  roomRun(bounce());
  CabledStation& alto = roomRun.station(0);
  roomRun.runUntilShown(&alto, executiveFont(), "Alto Executive/", MAX_CYCLES);
  for (int press = 0; press < 12; press++) {
    INFO(press);
    shoveAndEnd(&roomRun, press * CYCLES_BETWEEN_PRESSES);
  }
  roomRun.runFor(PAUSE_CYCLES);
  alto.type(WebRooms::typedBy(bounce().machine(0), "See the program"));
  roomRun.runUntilShown(&alto, executiveFont(), "Example use of process primitives - Bob Metcalfe", MAX_CYCLES);
}

TEST_SUITE_END();
