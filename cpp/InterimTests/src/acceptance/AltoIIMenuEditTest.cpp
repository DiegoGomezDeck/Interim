#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/CommittedRuns.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/ScreenArea.hpp"
#include "acceptance/ScreenPoint.hpp"
#include "acceptance/WebRooms.hpp"
#include "files/RunFolderFiles.hpp"
#include "input/MouseButton.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_PACK    = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("menuedit.dsk");
static const long long   BOOT_CYCLES     = 60000000;
static const long long   START_CYCLES    = 60000000;
static const long long   CLICK_CYCLES    = 4000000;
static const long long   TYPE_CYCLES     = 60000000;
static const long long   WRITE_CYCLES    = 100000000;
static const long long   COMPILE_CYCLES  = 200000000;
static const long long   LAMP_CYCLES     = 60000000;
static const ScreenPoint MIDDLE          = { 300, 300 };
static const ScreenPoint FIRST_CORNER    = { 100, 250 };
static const ScreenPoint FIRST_OPPOSITE  = { 250, 300 };
static const ScreenPoint IN_FIRST        = { 170, 270 };
static const ScreenPoint SECOND_CORNER   = { 320, 250 };
static const ScreenPoint SECOND_OPPOSITE = { 470, 300 };
static const ScreenPoint IN_SECOND       = { 390, 270 };
static const ScreenPoint SWITCH_THE_LAMP = { 167, 88 };
static const ScreenArea  WALL            = { 300, 500, 100, 20 };

static Room menuEdit() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("menuedit.json", runs.text("menuedit.json")));
}

static void moveTo(CabledRoomRun* roomRun, const ScreenPoint& point) {
  roomRun->station(0).moveMouseTo(point);
  roomRun->runFor(CLICK_CYCLES);
}

static void drag(CabledRoomRun* roomRun, const ScreenPoint& from, const ScreenPoint& to) {
  moveTo(roomRun, from);
  roomRun->station(0).press(MouseButton::RED);
  roomRun->runFor(CLICK_CYCLES);
  moveTo(roomRun, to);
  roomRun->station(0).release(MouseButton::RED);
  roomRun->runFor(CLICK_CYCLES);
}

static void click(CabledRoomRun* roomRun, const ScreenPoint& point) {
  drag(roomRun, point, point);
}

static void type(CabledRoomRun* roomRun, const std::string& text, long long cycles) {
  roomRun->station(0).type(text);
  roomRun->runFor(cycles);
}

static void command(CabledRoomRun* roomRun, const Room& room, const std::string& label, long long cycles) {
  type(roomRun, WebRooms::typedBy(room.machine(0), label), cycles);
}

static std::string allOf(char dot, const ScreenArea& area) {
  return std::string((size_t) (area.width * area.height), dot);
}

TEST_CASE("MenuEdit, in the run menuedit.json, writes a menu of two boxes that Lamp.bcpl, compiled with it, shows, and its first box turns the screen black, as its help says" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room = menuEdit();
  CabledRoomRun  roomRun(room);
  CabledStation& alto = roomRun.station(0);
  roomRun.runFor(BOOT_CYCLES);
  command(&roomRun, room, "Start MenuEdit", START_CYCLES);
  click(&roomRun, MIDDLE);
  drag(&roomRun, FIRST_CORNER, FIRST_OPPOSITE);
  drag(&roomRun, SECOND_CORNER, SECOND_OPPOSITE);
  click(&roomRun, IN_FIRST);
  type(&roomRun, "iSwitch the lamp\r", TYPE_CYCLES);
  type(&roomRun, "nlamp\r", TYPE_CYCLES);
  click(&roomRun, IN_FIRST);
  click(&roomRun, IN_SECOND);
  type(&roomRun, "iQuit\r", TYPE_CYCLES);
  type(&roomRun, "nquit\r", TYPE_CYCLES);
  alto.writeScreen("menuedit-boxes.png");
  type(&roomRun, "w\r", CLICK_CYCLES);
  type(&roomRun, "Lamp\r", WRITE_CYCLES);
  type(&roomRun, "q\r", TYPE_CYCLES);
  command(&roomRun, room, "Compile the program", COMPILE_CYCLES);
  command(&roomRun, room, "Compile the menu", COMPILE_CYCLES);
  command(&roomRun, room, "Join them", COMPILE_CYCLES);
  command(&roomRun, room, "Use the menu", LAMP_CYCLES);
  CHECK(alto.ink(WALL) == allOf('.', WALL));
  click(&roomRun, SWITCH_THE_LAMP);
  roomRun.runFor(LAMP_CYCLES);
  alto.writeScreen("menuedit-lamp.png");
  CHECK(alto.ink(WALL) == allOf('#', WALL));
}

TEST_SUITE_END();
