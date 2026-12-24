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
#include "acceptance/WebRooms.hpp"
#include "files/RunFolderFiles.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool       WITHOUT_PACK    = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("jam.dsk");
static const long long  BOOT_CYCLES     = 60000000;
static const long long  START_CYCLES    = 190000000;
static const long long  RAYS_CYCLES     = 480000000;
static const long long  ERASE_CYCLES    = 20000000;
static const long long  TOOLS_CYCLES    = 400000000;
static const long long  TREE_CYCLES     = 150000000;
static const long long  LETTER_CYCLES   = 100000000;
static const ScreenArea HORIZONTAL_RAYS = { 60, 508, 480, 1 };
static const ScreenArea STEM_OF_THE_T   = { 62, 500, 16, 76 };

static Room jam() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("jam.json", runs.text("jam.json")));
}

static void command(CabledRoomRun* roomRun, const Room& room, const std::string& label, long long cycles) {
  roomRun->station(0).type(WebRooms::typedBy(room.machine(0), label));
  roomRun->runFor(cycles);
}

static std::string allOf(char dot, const ScreenArea& area) {
  return std::string((size_t) (area.width * area.height), dot);
}

TEST_CASE("JaM, started by the commands of jam.json, draws rays of 250 dots around the point 300 300, and .erase leaves the drawing blank" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room    room = jam();
  CabledRoomRun roomRun(room);
  roomRun.runFor(BOOT_CYCLES);
  command(&roomRun, room, "Start JaM", START_CYCLES);
  command(&roomRun, room, "Draw the rays", RAYS_CYCLES);
  roomRun.station(0).writeScreen("jam-rays.png");
  CHECK(roomRun.station(0).ink(HORIZONTAL_RAYS) == allOf('#', HORIZONTAL_RAYS));
  command(&roomRun, room, "Clean the drawing", ERASE_CYCLES);
  CHECK(roomRun.station(0).ink(HORIZONTAL_RAYS) == allOf('.', HORIZONTAL_RAYS));
}

TEST_CASE("JaM loads util.jam and tree.jam with the commands of jam.json and draws the T of TREE where tree.jam puts its stem, twice as large" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room    room = jam();
  CabledRoomRun roomRun(room);
  roomRun.runFor(BOOT_CYCLES);
  command(&roomRun, room, "Start JaM", START_CYCLES);
  command(&roomRun, room, "Load the tools", TOOLS_CYCLES);
  command(&roomRun, room, "Load the tree", TREE_CYCLES);
  command(&roomRun, room, "Draw the tree", LETTER_CYCLES);
  roomRun.station(0).writeScreen("jam-tree.png");
  CHECK(roomRun.station(0).ink(STEM_OF_THE_T) == allOf('#', STEM_OF_THE_T));
}

TEST_SUITE_END();
