#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoFonts.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/ScreenArea.hpp"
#include "acceptance/ScreenPoint.hpp"
#include "demos/CommittedRuns.hpp"
#include "demos/WebRooms.hpp"
#include "files/RunFolderFiles.hpp"
#include "input/AltoKey.hpp"
#include "input/InputPacer.hpp"
#include "input/MouseButton.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"

#include <algorithm>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_PACK      = !AltoIIPROMs::present() || !AltoFonts::present() || !AltoIIDisks::builtDiabloPresent("straw.dsk44");
static const long long   MAX_CYCLES        = 200000000;
static const long long   PAUSE_CYCLES      = 10000000;
static const long long   PRESS_CYCLES      = 6000000;
static const long long   MENU_CYCLES       = 60000000;
static const long long   START_CYCLES      = 160000000;
static const long long   PAGE_CYCLES       = 380000000;
static const long long   PHOTOGRAPH_CYCLES = 560000000;
static const ScreenPoint MENU              = { 200, 100 };
static const ScreenPoint SPHERE            = { 205, 105 };
static const ScreenPoint COMMAS            = { 205, 128 };
static const ScreenPoint SAVED_PAGE        = { 205, 141 };
static const ScreenPoint ASIDE             = { 560, 790 };
static const ScreenPoint CLEAR_PLACE       = { 560, 100 };
static const ScreenPoint CENTRE            = { 284, 287 };
static const ScreenPoint WHITE_FLAG        = { 415, 276 };
static const ScreenPoint LIGHTER           = { 370, 276 };
static const ScreenPoint LOWER_PLACE       = { 205, 510 };
static const ScreenPoint INNER_CORNER      = { 180, 183 };
static const ScreenPoint NEW_CORNER        = { 230, 233 };
static const ScreenArea  PHOTOGRAPH        = { 172, 176, 224, 224 };
static const ScreenArea  LEFT_OF_CROP      = { 176, 180, 40, 220 };
static const ScreenArea  LOWER_PHOTOGRAPH  = { 210, 515, 220, 220 };
static const ScreenArea  OLD_ENGLISH       = { 460, 116, 90, 20 };

static Room straw() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("straw.json", runs.text("straw.json")));
}

static void moveTo(CabledRoomRun* roomRun, const ScreenPoint& point) {
  roomRun->station(0).moveMouseTo(point);
  roomRun->runFor(PRESS_CYCLES);
}

static void drag(CabledRoomRun* roomRun, MouseButton button, const ScreenPoint& from, const ScreenPoint& to) {
  moveTo(roomRun, from);
  roomRun->runFor(PAUSE_CYCLES);
  roomRun->station(0).press(button);
  roomRun->runFor(PRESS_CYCLES);
  moveTo(roomRun, to);
  roomRun->runFor(PAUSE_CYCLES);
  roomRun->station(0).release(button);
  roomRun->runFor(PRESS_CYCLES);
}

static void click(CabledRoomRun* roomRun, MouseButton button, const ScreenPoint& point) {
  drag(roomRun, button, point, point);
}

static void pressWithCTRL(CabledRoomRun* roomRun, AltoKey key, long long cycles) {
  InputPacer* pacer = roomRun->station(0).session()->input()->pacer();
  pacer->keyDown(AltoKey::CTRL);
  roomRun->runFor(PRESS_CYCLES);
  pacer->keyDown(key);
  roomRun->runFor(PRESS_CYCLES);
  pacer->keyUp(key);
  pacer->keyUp(AltoKey::CTRL);
  roomRun->runFor(cycles);
}

static void putCornerAt(CabledRoomRun* roomRun, const ScreenPoint& point) {
  InputPacer* pacer = roomRun->station(0).session()->input()->pacer();
  pacer->keyDown(AltoKey::CTRL);
  roomRun->runFor(PRESS_CYCLES);
  click(roomRun, MouseButton::RED, point);
  pacer->keyUp(AltoKey::CTRL);
}

static void choose(CabledRoomRun* roomRun, const ScreenPoint& file, long long cycles) {
  click(roomRun, MouseButton::RED, file);
  moveTo(roomRun, ASIDE);
  roomRun->runFor(cycles);
}

static void startStraw(CabledRoomRun* roomRun, const Room& room) {
  CabledStation& alto = roomRun->station(0);
  roomRun->runUntilShown(&alto, ALFontFile::read(AltoFonts::gacha12VeryThin()), "Alto Executive/", MAX_CYCLES);
  roomRun->runFor(PAUSE_CYCLES);
  alto.type(WebRooms::typedBy(room.machine(0), "Start Straw"));
  roomRun->runFor(START_CYCLES);
  moveTo(roomRun, MENU);
  roomRun->runFor(PAUSE_CYCLES);
}

static void openThePhotograph(CabledRoomRun* roomRun, const Room& room) {
  startStraw(roomRun, room);
  choose(roomRun, SPHERE, PHOTOGRAPH_CYCLES);
  click(roomRun, MouseButton::BLUE, CENTRE);
  roomRun->runFor(MENU_CYCLES);
}

static long dots(const std::string& ink) {
  return std::count(ink.begin(), ink.end(), '#');
}

TEST_CASE("Straw, in the run straw.json, makes a photograph lighter, puts it lower and adds a drawing and its Old English letters to the page, as its help says" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room = straw();
  CabledRoomRun  roomRun(room);
  CabledStation& alto = roomRun.station(0);
  openThePhotograph(&roomRun, room);
  const long dotsAtFirst = dots(alto.ink(PHOTOGRAPH));
  REQUIRE(dotsAtFirst > 0);
  click(&roomRun, MouseButton::YELLOW, CENTRE);
  roomRun.runFor(MENU_CYCLES);
  drag(&roomRun, MouseButton::RED, WHITE_FLAG, LIGHTER);
  moveTo(&roomRun, ASIDE);
  roomRun.runFor(PHOTOGRAPH_CYCLES);
  alto.writeScreen("straw-lighter.png");
  CHECK(dots(alto.ink(PHOTOGRAPH)) < dotsAtFirst);
  putCornerAt(&roomRun, LOWER_PLACE);
  moveTo(&roomRun, ASIDE);
  roomRun.runFor(PHOTOGRAPH_CYCLES);
  click(&roomRun, MouseButton::BLUE, CLEAR_PLACE);
  moveTo(&roomRun, MENU);
  pressWithCTRL(&roomRun, AltoKey::I, MENU_CYCLES);
  choose(&roomRun, COMMAS, PAGE_CYCLES);
  alto.writeScreen("straw-page.png");
  CHECK(dots(alto.ink(LOWER_PHOTOGRAPH)) > 0);
  CHECK(dots(alto.ink(OLD_ENGLISH)) > 0);
}

TEST_CASE("Straw, in the run straw.json, cuts a photograph by a corner and goes back to the Executive, as its help says" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room = straw();
  CabledRoomRun  roomRun(room);
  CabledStation& alto = roomRun.station(0);
  openThePhotograph(&roomRun, room);
  REQUIRE(dots(alto.ink(LEFT_OF_CROP)) > 0);
  drag(&roomRun, MouseButton::BLUE, INNER_CORNER, NEW_CORNER);
  moveTo(&roomRun, ASIDE);
  roomRun.runFor(PHOTOGRAPH_CYCLES);
  alto.writeScreen("straw-cut.png");
  CHECK(dots(alto.ink(LEFT_OF_CROP)) == 0);
  CHECK(dots(alto.ink(PHOTOGRAPH)) > 0);
  pressWithCTRL(&roomRun, AltoKey::Q, PAUSE_CYCLES);
  roomRun.runUntilShown(&alto, ALFontFile::read(AltoFonts::gacha12VeryThin()), "Alto Executive/", MAX_CYCLES);
}

TEST_CASE("Straw, in the run straw.json, saves a page with a photograph and opens it again with its lights and shadows" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room = straw();
  CabledRoomRun  roomRun(room);
  CabledStation& alto = roomRun.station(0);
  openThePhotograph(&roomRun, room);
  click(&roomRun, MouseButton::BLUE, CLEAR_PLACE);
  roomRun.runFor(MENU_CYCLES);
  const long dotsAtFirst = dots(alto.ink(PHOTOGRAPH));
  pressWithCTRL(&roomRun, AltoKey::O, PAUSE_CYCLES);
  alto.type(WebRooms::typedBy(room.machine(0), "Name the page to save"));
  roomRun.runFor(PAGE_CYCLES);
  pressWithCTRL(&roomRun, AltoKey::Q, PAUSE_CYCLES);
  startStraw(&roomRun, room);
  alto.writeScreen("straw-saved-list.png");
  choose(&roomRun, SAVED_PAGE, PHOTOGRAPH_CYCLES);
  alto.writeScreen("straw-saved.png");
  CHECK(dots(alto.ink(PHOTOGRAPH)) == dotsAtFirst);
}

TEST_SUITE_END();
