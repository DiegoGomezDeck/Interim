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

#include <algorithm>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_PACK        = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("poppy.dsk");
static const long long   BOOT_CYCLES         = 60000000;
static const long long   START_CYCLES        = 125000000;
static const long long   CLICK_CYCLES        = 3000000;
static const long long   PROMPT_CYCLES       = 10000000;
static const long long   FIRST_LETTER_CYCLES = 6000000;
static const long long   PAGE_CYCLES         = 120000000;
static const ScreenPoint GET                 = { 47, 57 };
static const ScreenPoint BACK                = { 87, 57 };
static const ScreenPoint DEFINE              = { 200, 57 };
static const ScreenPoint AS_HERE             = { 255, 57 };
static const ScreenPoint DIRECTORIES         = { 60, 449 };
static const ScreenPoint FONTS               = { 45, 491 };
static const ScreenPoint POPPY               = { 45, 589 };
static const ScreenPoint HOW_TO_GET_STARTED  = { 80, 225 };
static const ScreenArea  PAGE                = { 0, 121, 606, 687 };
static const ScreenArea  FONTS_TERM          = { 30, 484, 40, 13 };

static Room poppy() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("poppy.json", runs.text("poppy.json")));
}

static void click(CabledRoomRun* roomRun, const ScreenPoint& point, long long cycles) {
  CabledStation& alto = roomRun->station(0);
  alto.moveMouseTo(point);
  roomRun->runFor(CLICK_CYCLES);
  alto.press(MouseButton::RED);
  roomRun->runFor(CLICK_CYCLES);
  alto.release(MouseButton::RED);
  roomRun->runFor(CLICK_CYCLES);
  alto.moveMouseTo(BACK);
  roomRun->runFor(cycles);
}

static void answer(CabledRoomRun* roomRun, const std::string& text, long long cycles) {
  CabledStation& alto = roomRun->station(0);
  alto.type(text.substr(0, 1));
  roomRun->runFor(FIRST_LETTER_CYCLES);
  alto.type(text.substr(1) + "\r");
  roomRun->runFor(cycles);
}

static std::string page(CabledRoomRun* roomRun) {
  return roomRun->station(0).ink(PAGE);
}

static std::string pageAt(CabledRoomRun* roomRun, const ScreenPoint& link) {
  click(roomRun, link, PAGE_CYCLES);
  return page(roomRun);
}

static long long blackDots(CabledRoomRun* roomRun, const ScreenArea& area) {
  const std::string ink = roomRun->station(0).ink(area);
  return std::count(ink.begin(), ink.end(), '#');
}

static void openTheNet(CabledRoomRun* roomRun, const Room& room) {
  roomRun->runFor(BOOT_CYCLES);
  roomRun->station(0).type(WebRooms::typedBy(room.machine(0), "Poppy"));
  roomRun->runFor(START_CYCLES);
  click(roomRun, GET, PROMPT_CYCLES);
  answer(roomRun, "Documentation.Root", PAGE_CYCLES);
}

TEST_CASE("Poppy, in the run poppy.json, goes from the net of documents to its own document and to how to get it by clicking two links, and Back returns through both, as its help says" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room    room = poppy();
  CabledRoomRun roomRun(room);
  openTheNet(&roomRun, room);
  const std::string net      = page(&roomRun);
  const std::string document = pageAt(&roomRun, POPPY);
  const std::string howTo    = pageAt(&roomRun, HOW_TO_GET_STARTED);
  roomRun.station(0).writeScreen("poppy-how-to.png");
  CHECK(document != net);
  CHECK(howTo != document);
  CHECK(pageAt(&roomRun, BACK) == document);
  CHECK(pageAt(&roomRun, BACK) == net);
}

TEST_CASE("Poppy, in the run poppy.json, turns Fonts bold once it is defined as here, in Directories, and Fonts then opens Directories, as its help says" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room    room = poppy();
  CabledRoomRun roomRun(room);
  openTheNet(&roomRun, room);
  const long long undefined = blackDots(&roomRun, FONTS_TERM);
  click(&roomRun, DEFINE, PROMPT_CYCLES);
  answer(&roomRun, "Fonts", PAGE_CYCLES);
  click(&roomRun, DIRECTORIES, PAGE_CYCLES);
  const std::string directories = pageAt(&roomRun, AS_HERE);
  click(&roomRun, BACK, PAGE_CYCLES);
  roomRun.station(0).writeScreen("poppy-new-link.png");
  CHECK(blackDots(&roomRun, FONTS_TERM) > undefined);
  CHECK(page(&roomRun) != directories);
  CHECK(pageAt(&roomRun, FONTS) == directories);
}

TEST_SUITE_END();
