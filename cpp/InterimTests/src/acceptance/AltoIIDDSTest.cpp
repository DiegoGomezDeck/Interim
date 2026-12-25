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

static const bool        WITHOUT_PACK        = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("dds.dsk");
static const long long   BOOT_CYCLES         = 60000000;
static const long long   START_CYCLES        = 330000000;
static const long long   CLICK_CYCLES        = 4000000;
static const long long   DISPLAY_CYCLES      = 100000000;
static const ScreenPoint CHART               = { 402, 164 };
static const ScreenPoint CONTENTS            = { 472, 180 };
static const ScreenPoint SELSPEC             = { 26, 244 };
static const ScreenPoint GARDEN_OLD          = { 50, 318 };
static const ScreenPoint DELETE              = { 177, 144 };
static const ScreenPoint DATA                = { 300, 600 };
static const ScreenArea  EDGE_OF_THE_CHART   = { 16, 300, 1, 100 };
static const ScreenArea  END_OF_FOUR_MEMOS   = { 16, 356, 90, 11 };
static const ScreenArea  BELOW_FOUR_MEMOS    = { 0, 380, 600, 60 };

static Room dds() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("dds.json", runs.text("dds.json")));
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

static void showData(CabledRoomRun* roomRun) {
  roomRun->station(0).moveMouseTo(DATA);
  roomRun->runFor(DISPLAY_CYCLES);
}

static void start(CabledRoomRun* roomRun, const Room& room) {
  roomRun->runFor(BOOT_CYCLES);
  roomRun->station(0).type(WebRooms::typedBy(room.machine(0), "Start DDS"));
  roomRun->runFor(START_CYCLES);
}

static bool isAll(char dot, const std::string& ink) {
  return ink.find_first_not_of(dot) == std::string::npos;
}

TEST_CASE("DDS, in the run dds.json, draws the disk as a chart with RED on (chart), and lists its files again with BLUE, as its help says" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room = dds();
  CabledRoomRun  roomRun(room);
  CabledStation& alto = roomRun.station(0);
  start(&roomRun, room);
  click(&roomRun, MouseButton::RED, CHART);
  showData(&roomRun);
  alto.writeScreen("dds-chart.png");
  CHECK(isAll('#', alto.ink(EDGE_OF_THE_CHART)));
  click(&roomRun, MouseButton::BLUE, CHART);
  showData(&roomRun);
  CHECK_FALSE(isAll('#', alto.ink(EDGE_OF_THE_CHART)));
}

TEST_CASE("DDS, in the run dds.json, selects the four memos, shows their texts and deletes the old one, as its help says" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room = dds();
  CabledRoomRun  roomRun(room);
  CabledStation& alto = roomRun.station(0);
  start(&roomRun, room);
  click(&roomRun, MouseButton::RED, SELSPEC);
  alto.type(WebRooms::typedBy(room.machine(0), "Select the memos"));
  showData(&roomRun);
  alto.writeScreen("dds-memos.png");
  CHECK_FALSE(isAll('.', alto.ink(END_OF_FOUR_MEMOS)));
  CHECK(isAll('.', alto.ink(BELOW_FOUR_MEMOS)));
  click(&roomRun, MouseButton::RED, CONTENTS);
  showData(&roomRun);
  alto.writeScreen("dds-contents.png");
  CHECK_FALSE(isAll('.', alto.ink(BELOW_FOUR_MEMOS)));
  click(&roomRun, MouseButton::BLUE, CONTENTS);
  showData(&roomRun);
  click(&roomRun, MouseButton::RED, GARDEN_OLD);
  click(&roomRun, MouseButton::RED, DELETE);
  alto.type("\r");
  showData(&roomRun);
  alto.writeScreen("dds-deleted.png");
  CHECK(isAll('.', alto.ink(END_OF_FOUR_MEMOS)));
}

TEST_SUITE_END();
