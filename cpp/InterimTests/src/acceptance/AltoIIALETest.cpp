#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/ScreenArea.hpp"
#include "acceptance/ScreenPoint.hpp"
#include "demos/CommittedRuns.hpp"
#include "demos/WebRooms.hpp"
#include "files/PackFileWords.hpp"
#include "files/RunFolderFiles.hpp"
#include "input/AltoKey.hpp"
#include "input/KeysetKey.hpp"
#include "input/MouseButton.hpp"

#include <string>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

using KeysetChord = std::vector<KeysetKey>;

static const bool        WITHOUT_PACK          = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("ale.dsk");
static const long long   BOOT_CYCLES           = 60000000;
static const long long   START_CYCLES          = 90000000;
static const long long   KEY_CYCLES            = 6000000;
static const long long   APPROACH_CYCLES       = 15000000;
static const long long   COMMAND_CYCLES        = 30000000;
static const long long   FILE_CYCLES           = 60000000;
static const long long   PLAN_CYCLES           = 260000000;
static const int         APPROACHES            = 3;
static const KeysetChord NO_KEYSET             = {};
static const KeysetKey   ALPHA                 = KeysetKey::KEY_0;
static const KeysetKey   BETA                  = KeysetKey::KEY_1;
static const KeysetKey   MOVE                  = KeysetKey::KEY_2;
static const KeysetKey   DRAW                  = KeysetKey::KEY_3;
static const ScreenPoint ISLAND_TOP_LEFT       = { 266, 484 };
static const ScreenPoint ISLAND_BOTTOM_RIGHT   = { 404, 574 };
static const ScreenPoint TABLE_TOP_LEFT        = { 122, 432 };
static const ScreenPoint TABLE_TOP_RIGHT       = { 202, 432 };
static const ScreenPoint TABLE_BOTTOM_RIGHT    = { 202, 482 };
static const ScreenPoint TABLE_BOTTOM_LEFT     = { 122, 482 };
static const ScreenPoint TABLE_NAME            = { 134, 456 };
static const ScreenPoint KITCHEN_TOP_LEFT      = { 80, 330 };
static const ScreenPoint KITCHEN_BOTTOM_RIGHT  = { 330, 580 };
static const ScreenArea  SOURCE_X              = { 244, 35, 18, 8 };
static const ScreenArea  DEST_X                = { 435, 35, 18, 8 };
static const ScreenArea  TABLE_BOTTOM          = { 140, 490, 50, 1 };
static const std::string INCHES_129            = ".#.....###....###."
                                                 "##....#...#..#...#"
                                                 ".#....#...#..#...#"
                                                 ".#.......#...#...#"
                                                 ".#......#.....####"
                                                 ".#.....#.........#"
                                                 ".#....#......#...#"
                                                 "####..#####...###.";
static const std::string INCHES_198            = "..#.....###....###"
                                                 ".##....#...#..#..."
                                                 "#.#....#...#..#..."
                                                 "..#....#...#...###"
                                                 "..#.....####..#..."
                                                 "..#........#..#..."
                                                 "..#....#...#..#..."
                                                 "#####...###....###";
static const std::string WHOLE_LINE            = std::string(TABLE_BOTTOM.width, '#');

static Room ale() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("ale.json", runs.text("ale.json")));
}

static void command(CabledRoomRun* roomRun, const Room& room, const std::string& label, long long cycles) {
  roomRun->station(0).type(WebRooms::typedBy(room.machine(0), label));
  roomRun->runFor(cycles);
}

static void strikeWithCTRL(CabledRoomRun* roomRun, AltoKey key) {
  InputPacer* const keyboard = roomRun->station(0).session()->input()->pacer();
  keyboard->keyDown(AltoKey::CTRL);
  roomRun->runFor(KEY_CYCLES);
  keyboard->keyDown(key);
  roomRun->runFor(KEY_CYCLES);
  keyboard->keyUp(key);
  roomRun->runFor(KEY_CYCLES);
  keyboard->keyUp(AltoKey::CTRL);
  roomRun->runFor(KEY_CYCLES);
}

static void hold(CabledRoomRun* roomRun, const KeysetChord& keys) {
  for (const KeysetKey key : keys) {
    roomRun->station(0).session()->input()->pacer()->keysetKeyDown(key);
  }
  roomRun->runFor(KEY_CYCLES);
}

static void letGo(CabledRoomRun* roomRun, const KeysetChord& keys) {
  for (const KeysetKey key : keys) {
    roomRun->station(0).session()->input()->pacer()->keysetKeyUp(key);
  }
  roomRun->runFor(KEY_CYCLES);
}

static void chord(CabledRoomRun* roomRun, const KeysetChord& keys, long long cycles) {
  hold(roomRun, keys);
  letGo(roomRun, keys);
  roomRun->runFor(cycles);
}

static void mark(CabledRoomRun* roomRun, MouseButton button, const ScreenPoint& point, const KeysetChord& keys) {
  CabledStation& alto = roomRun->station(0);
  for (int approach = 0; approach < APPROACHES; approach++) {
    alto.moveMouseTo(point);
    roomRun->runFor(APPROACH_CYCLES);
  }
  hold(roomRun, keys);
  alto.press(button);
  roomRun->runFor(KEY_CYCLES);
  alto.release(button);
  roomRun->runFor(KEY_CYCLES);
  letGo(roomRun, keys);
  roomRun->runFor(APPROACH_CYCLES);
}

static void drawStraightTo(CabledRoomRun* roomRun, const ScreenPoint& corner) {
  mark(roomRun, MouseButton::YELLOW, corner, NO_KEYSET);
  chord(roomRun, { ALPHA, DRAW }, COMMAND_CYCLES);
}

static void openThePlan(CabledRoomRun* roomRun, const Room& room) {
  roomRun->runFor(BOOT_CYCLES);
  command(roomRun, room, "Start ALE", START_CYCLES);
  strikeWithCTRL(roomRun, AltoKey::I);
  command(roomRun, room, "Name the plan", PLAN_CYCLES);
}

TEST_CASE("ALE, in the run ale.json, opens the plan of a kitchen and measures its island, 69 inches wide, with the marks of RED and YELLOW, as its help says" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room = ale();
  CabledRoomRun  roomRun(room);
  CabledStation& alto = roomRun.station(0);
  openThePlan(&roomRun, room);
  mark(&roomRun, MouseButton::RED, ISLAND_TOP_LEFT, { ALPHA });
  mark(&roomRun, MouseButton::YELLOW, ISLAND_BOTTOM_RIGHT, { ALPHA });
  alto.writeScreen("ale-island.png");
  CHECK(alto.ink(SOURCE_X) == INCHES_129);
  CHECK(alto.ink(DEST_X) == INCHES_198);
}

TEST_CASE("ALE, in the run ale.json, draws a table in the kitchen, writes its name, enlarges a piece, shows it all again and writes the plan on the disk, as its help says" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room = ale();
  CabledRoomRun  roomRun(room);
  CabledStation& alto = roomRun.station(0);
  openThePlan(&roomRun, room);
  CHECK(alto.ink(TABLE_BOTTOM) != WHOLE_LINE);
  mark(&roomRun, MouseButton::RED, TABLE_TOP_LEFT, NO_KEYSET);
  for (const ScreenPoint& corner : { TABLE_TOP_RIGHT, TABLE_BOTTOM_RIGHT, TABLE_BOTTOM_LEFT, TABLE_TOP_LEFT }) {
    drawStraightTo(&roomRun, corner);
  }
  mark(&roomRun, MouseButton::RED, TABLE_NAME, NO_KEYSET);
  alto.type("table\r");
  roomRun.runFor(COMMAND_CYCLES);
  alto.writeScreen("ale-table.png");
  CHECK(alto.ink(TABLE_BOTTOM) == WHOLE_LINE);
  mark(&roomRun, MouseButton::RED, KITCHEN_TOP_LEFT, { BETA });
  mark(&roomRun, MouseButton::YELLOW, KITCHEN_BOTTOM_RIGHT, { BETA });
  chord(&roomRun, { BETA, MOVE }, PLAN_CYCLES);
  alto.writeScreen("ale-enlarged.png");
  CHECK(alto.ink(TABLE_BOTTOM) != WHOLE_LINE);
  chord(&roomRun, { ALPHA, BETA, MOVE }, PLAN_CYCLES);
  CHECK(alto.ink(TABLE_BOTTOM) == WHOLE_LINE);
  strikeWithCTRL(&roomRun, AltoKey::O);
  alto.type("Mine.ale\r");
  roomRun.runFor(FILE_CYCLES);
  CHECK(PackFileWords::bytesOf(alto.pack(), "Mine.ale").find("table") != std::string::npos);
  strikeWithCTRL(&roomRun, AltoKey::Q);
  alto.type("y");
  roomRun.runFor(FILE_CYCLES);
  alto.writeScreen("ale-left.png");
}

TEST_SUITE_END();
