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
#include "input/MouseButton.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_PACK      = !AltoIIPROMs::present() || !AltoFonts::present() || !AltoIIDisks::goodDiabloPresent("loom.dsk");
static const long long   MAX_CYCLES        = 500000000;
static const long long   LOADING_CYCLES    = 500000000;
static const long long   WINDOW_CYCLES     = 60000000;
static const long long   WEAVING_CYCLES    = 150000000;
static const long long   PAUSE_CYCLES      = 10000000;
static const long long   MOUSE_CYCLES      = 3000000;
static const long long   KEY_CYCLES        = 1000000;
static const ScreenPoint TITLE_OF_CHESS    = { 300, 184 };
static const ScreenPoint LOOM_TOOL         = { 208, 436 };
static const ScreenPoint FROM              = { 100, 191 };
static const ScreenPoint LOAD              = { 50, 191 };
static const ScreenPoint WARP_ORDER        = { 105, 94 };
static const ScreenPoint TO                = { 355, 203 };
static const ScreenPoint DUMP              = { 275, 203 };
static const ScreenPoint STD_PEDAL         = { 230, 219 };
static const ScreenPoint REPAINT           = { 105, 219 };
static const ScreenPoint QUIT              = { 350, 219 };
static const ScreenArea  FIRST_THREADS     = { 27, 254, 200, 1 };
static const std::string STAR_OF_THE_CLOTH = "111000000000100000000011";
static const std::string DIAMONDS          = "100000001000000010000000";
static const int         THREAD_WIDTH      = 8;

static Room loom() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("loom.json", runs.text("loom.json")));
}

static void command(CabledRoomRun* roomRun, const std::string& label) {
  roomRun->station(0).type(WebRooms::typedBy(loom().machine(0), label));
  roomRun->runUntilTyped(0);
  roomRun->runFor(PAUSE_CYCLES);
}

static void write(CabledRoomRun* roomRun, const std::string& text) {
  roomRun->station(0).type(text);
  roomRun->runUntilTyped(0);
  roomRun->runFor(PAUSE_CYCLES);
}

static void moveTo(CabledRoomRun* roomRun, const ScreenPoint& point) {
  roomRun->station(0).moveMouseTo(point);
  roomRun->runFor(MOUSE_CYCLES);
}

static void moveUntilThePointerKeepsItsShape(CabledRoomRun* roomRun, const ScreenPoint& point) {
  moveTo(roomRun, point);
  moveTo(roomRun, point);
}

static void click(CabledRoomRun* roomRun, MouseButton button, const ScreenPoint& point) {
  moveUntilThePointerKeepsItsShape(roomRun, point);
  roomRun->station(0).press(button);
  roomRun->runFor(MOUSE_CYCLES);
  roomRun->station(0).release(button);
  roomRun->runFor(PAUSE_CYCLES);
}

static void erase(CabledRoomRun* roomRun) {
  InputPacer* keys = roomRun->station(0).session()->input()->pacer();
  keys->keyDown(AltoKey::DEL);
  roomRun->runFor(KEY_CYCLES);
  keys->keyUp(AltoKey::DEL);
  roomRun->runFor(PAUSE_CYCLES);
}

static std::string firstRowOfTheCloth(CabledRoomRun* roomRun) {
  const std::string ink = roomRun->station(0).ink(FIRST_THREADS);
  std::string       threads;
  for (size_t left = 0; left < ink.size(); left += THREAD_WIDTH) {
    threads += ink.substr(left, THREAD_WIDTH).find('#') == std::string::npos ? '0' : '1';
  }
  return threads;
}

TEST_CASE("Loom, in the run loom.json, puts the chess away, weaves Puritan Maiden and then a cloth with other threads, and keeps it on the disk, as its help says; written to build/InterimTests/loom-puritan-maiden.png and loom-diamonds.png" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const ALFont   executive = ALFontFile::read(AltoFonts::gacha12VeryThin());
  CabledRoomRun  roomRun(loom());
  CabledStation& alto      = roomRun.station(0);
  roomRun.runUntilShown(&alto, executive, "Alto Executive/", MAX_CYCLES);
  roomRun.runFor(PAUSE_CYCLES);
  command(&roomRun, "Start Loom");
  roomRun.runFor(LOADING_CYCLES);
  click(&roomRun, MouseButton::BLUE, TITLE_OF_CHESS);
  roomRun.runFor(WINDOW_CYCLES);
  click(&roomRun, MouseButton::BLUE, LOOM_TOOL);
  roomRun.runFor(WINDOW_CYCLES);

  click(&roomRun, MouseButton::RED, FROM);
  write(&roomRun, "puritan-maiden");
  click(&roomRun, MouseButton::RED, LOAD);
  roomRun.runFor(WINDOW_CYCLES);
  click(&roomRun, MouseButton::RED, REPAINT);
  roomRun.runFor(WEAVING_CYCLES);
  alto.writeScreen("loom-puritan-maiden.png");
  CHECK(firstRowOfTheCloth(&roomRun).substr(0, STAR_OF_THE_CLOTH.size()) == STAR_OF_THE_CLOTH);

  click(&roomRun, MouseButton::RED, WARP_ORDER);
  erase(&roomRun);
  command(&roomRun, "Thread the loom");
  click(&roomRun, MouseButton::RED, STD_PEDAL);
  click(&roomRun, MouseButton::RED, REPAINT);
  roomRun.runFor(WEAVING_CYCLES);
  alto.writeScreen("loom-diamonds.png");
  CHECK(firstRowOfTheCloth(&roomRun).substr(0, DIAMONDS.size()) == DIAMONDS);

  click(&roomRun, MouseButton::RED, TO);
  write(&roomRun, "mine");
  click(&roomRun, MouseButton::RED, DUMP);
  roomRun.runFor(WINDOW_CYCLES);
  click(&roomRun, MouseButton::RED, QUIT);
  roomRun.runUntilShown(&alto, executive, "Alto Executive/", MAX_CYCLES);
  command(&roomRun, "Read the pattern");
  roomRun.runUntilShown(&alto, executive, "1-5-2", MAX_CYCLES);
}

TEST_SUITE_END();
