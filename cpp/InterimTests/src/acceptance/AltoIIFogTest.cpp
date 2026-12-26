#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/LaurelUser.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/ScreenArea.hpp"
#include "acceptance/ScreenPoint.hpp"
#include "demos/CommittedRuns.hpp"
#include "demos/WebRooms.hpp"
#include "files/RunFolderFiles.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_PACK      = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("fog.dsk");
static const long long   BOOT_CYCLES       = 60000000;
static const long long   LAUREL_CYCLES     = 500000000;
static const long long   MOVE_CYCLES       = 6000000;
static const long long   PROMPT_CYCLES     = 10000000;
static const long long   READING_CYCLES    = 180000000;
static const long long   ANALYSIS_CYCLES   = 200000000;
static const ScreenPoint GET               = { 287, 513 };
static const ScreenPoint RUN               = { 411, 513 };
static const ScreenArea  INDEX_OF_FABLE    = { 376, 473, 7, 8 };
static const ScreenArea  INDEX_OF_SPEECH   = { 389, 449, 9, 8 };
static const std::string THREE             = ".##...."
                                             "#..#..."
                                             "...#..."
                                             ".##...."
                                             "...#..."
                                             "...#..."
                                             "#..#..#"
                                             ".##...#";
static const std::string TEN               = ".#....##."
                                             "##...#..#"
                                             ".#...#..#"
                                             ".#...#..#"
                                             ".#...#..#"
                                             ".#...#..#"
                                             ".#...#..#"
                                             "###...##.";

static Room fog() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("fog.json", runs.text("fog.json")));
}

static void command(CabledRoomRun* roomRun, const Room& room, const std::string& label, long long cycles) {
  roomRun->station(0).type(WebRooms::typedBy(room.machine(0), label));
  roomRun->runFor(cycles);
}

static void invoke(CabledRoomRun* roomRun, const ScreenPoint& word) {
  roomRun->station(0).moveMouseTo(word);
  roomRun->runFor(MOVE_CYCLES);
  LaurelUser(roomRun, &roomRun->station(0)).invoke(word.x, word.y);
  roomRun->runFor(PROMPT_CYCLES);
}

static void measure(CabledRoomRun* roomRun, const Room& room, const std::string& text) {
  invoke(roomRun, GET);
  command(roomRun, room, text, READING_CYCLES);
  invoke(roomRun, RUN);
  command(roomRun, room, "Run Fog", ANALYSIS_CYCLES);
}

TEST_CASE("Fog, opened in Laurel by the commands of fog.json, gives the fable of the hare the index 3 and the speech of Gettysburg the index 10, as its help says" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room = fog();
  CabledRoomRun  roomRun(room);
  CabledStation& alto = roomRun.station(0);
  roomRun.runFor(BOOT_CYCLES);
  command(&roomRun, room, "Open Laurel", LAUREL_CYCLES);
  measure(&roomRun, room, "Get the fable");
  alto.writeScreen("fog-hare.png");
  CHECK(alto.ink(INDEX_OF_FABLE) == THREE);
  measure(&roomRun, room, "Get the speech");
  alto.writeScreen("fog-gettysburg.png");
  CHECK(alto.ink(INDEX_OF_SPEECH) == TEN);
}

TEST_SUITE_END();
