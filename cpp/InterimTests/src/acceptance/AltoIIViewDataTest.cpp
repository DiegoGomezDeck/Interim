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

static const bool        WITHOUT_PACK      = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("viewdata.dsk");
static const long long   BOOT_CYCLES       = 60000000;
static const long long   START_CYCLES      = 60000000;
static const long long   CLICK_CYCLES      = 3000000;
static const long long   PROMPT_CYCLES     = 10000000;
static const long long   DRAWING_CYCLES    = 450000000;
static const ScreenPoint OUT_OF_THE_WAY    = { 550, 700 };
static const ScreenArea  PLOT              = { 0, 0, 606, 560 };
static const ScreenArea  ABOVE_THE_SURFACE = { 295, 150, 45, 50 };

static Room viewData() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("viewdata.json", runs.text("viewdata.json")));
}

static void click(CabledRoomRun* roomRun, MouseButton button, const ScreenPoint& point) {
  CabledStation& alto = roomRun->station(0);
  alto.moveMouseTo(point);
  roomRun->runFor(CLICK_CYCLES);
  alto.press(button);
  roomRun->runFor(CLICK_CYCLES);
  alto.release(button);
  roomRun->runFor(PROMPT_CYCLES);
}

static std::string drawing(CabledRoomRun* roomRun) {
  CabledStation& alto = roomRun->station(0);
  alto.moveMouseTo(OUT_OF_THE_WAY);
  roomRun->runFor(DRAWING_CYCLES);
  return alto.ink(PLOT);
}

static bool isBlank(const std::string& ink) {
  return ink.find('#') == std::string::npos;
}

TEST_CASE("ViewData, in the run viewdata.json, draws the table it offers, zooms in on a rectangle, goes back to the same overview and draws the surface from another side, higher, as its help says" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room = viewData();
  CabledRoomRun  roomRun(room);
  CabledStation& alto = roomRun.station(0);
  roomRun.runFor(BOOT_CYCLES);
  alto.type(WebRooms::typedBy(room.machine(0), "ViewData"));
  roomRun.runFor(START_CYCLES);
  alto.type("\r\r\r\r");
  const std::string overview = drawing(&roomRun);
  CHECK_FALSE(isBlank(overview));
  CHECK(isBlank(alto.ink(ABOVE_THE_SURFACE)));
  click(&roomRun, MouseButton::RED, { 300, 300 });
  click(&roomRun, MouseButton::RED, { 200, 200 });
  click(&roomRun, MouseButton::RED, { 400, 350 });
  CHECK(drawing(&roomRun) != overview);
  alto.writeScreen("viewdata-zoom.png");
  click(&roomRun, MouseButton::BLUE, { 300, 300 });
  CHECK(drawing(&roomRun) == overview);
  click(&roomRun, MouseButton::YELLOW, { 300, 300 });
  click(&roomRun, MouseButton::RED, { 100, 440 });
  click(&roomRun, MouseButton::RED, { 400, 500 });
  click(&roomRun, MouseButton::RED, { 540, 330 });
  click(&roomRun, MouseButton::RED, { 100, 300 });
  CHECK(drawing(&roomRun) != overview);
  CHECK_FALSE(isBlank(alto.ink(ABOVE_THE_SURFACE)));
  alto.writeScreen("viewdata-new-view.png");
}

TEST_SUITE_END();
