#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/CommittedRuns.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/PackFileWords.hpp"
#include "acceptance/ScreenPoint.hpp"
#include "acceptance/WebRooms.hpp"
#include "files/RunFolderFiles.hpp"
#include "input/AltoKey.hpp"
#include "input/MouseButton.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_PACK  = !AltoIPROMs::present() || !AltoIIDisks::goodDiabloPresent("gypsy.dsk");
static const long long   BOOT_CYCLES   = 60000000;
static const long long   ANSWER_CYCLES = 80000000;
static const long long   CLICK_CYCLES  = 3000000;
static const long long   TYPING_CYCLES = 20000000;
static const ScreenPoint FIND          = { 34, 224 };
static const ScreenPoint FETCH         = { 34, 140 };
static const ScreenPoint WORD_START    = { 24, 99 };
static const ScreenPoint WORD_END      = { 50, 99 };
static const ScreenPoint AFTER_TEXT    = { 200, 99 };
static const ScreenPoint FILE_IT       = { 432, 66 };
static const std::string DOCUMENT      = "gypsy-s2-v0.file";

static Room gypsy() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("gypsy.json", runs.text("gypsy.json")));
}

static void type(CabledRoomRun* roomRun, const std::string& text, long long cycles) {
  roomRun->station(0).type(text);
  roomRun->runFor(cycles);
}

static void drag(CabledRoomRun* roomRun, const ScreenPoint& from, const ScreenPoint& to) {
  CabledStation& alto = roomRun->station(0);
  alto.moveMouseTo(from);
  roomRun->runFor(CLICK_CYCLES);
  alto.press(MouseButton::RED);
  roomRun->runFor(CLICK_CYCLES);
  alto.moveMouseTo(to);
  roomRun->runFor(CLICK_CYCLES);
  alto.release(MouseButton::RED);
  roomRun->runFor(TYPING_CYCLES);
}

static void click(CabledRoomRun* roomRun, const ScreenPoint& point, long long cycles) {
  drag(roomRun, point, point);
  roomRun->runFor(cycles);
}

static void cut(CabledRoomRun* roomRun) {
  InputPacer* pacer = roomRun->station(0).session()->input()->pacer();
  pacer->keyDown(AltoKey::ESC);
  roomRun->runFor(CLICK_CYCLES);
  pacer->keyUp(AltoKey::ESC);
  roomRun->runFor(TYPING_CYCLES);
}

static void paste(CabledRoomRun* roomRun) {
  InputPacer* pacer = roomRun->station(0).session()->input()->pacer();
  pacer->keyDown(AltoKey::SHIFT_LEFT);
  roomRun->runFor(CLICK_CYCLES);
  cut(roomRun);
  pacer->keyUp(AltoKey::SHIFT_LEFT);
  roomRun->runFor(CLICK_CYCLES);
}

static std::string textOf(const CabledStation& alto, const std::string& file) {
  std::string text;
  for (const unsigned short word : PackFileWords::of(alto.pack(), file)) {
    text += static_cast<char>(word >> 8);
    text += static_cast<char>(word & 0377);
  }
  return text;
}

TEST_CASE("Gypsy, started by the commands of gypsy.json, cuts a word with ESC, pastes it with Shift+ESC after the others and saves the document with File, as its help says" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room    room = gypsy();
  CabledRoomRun roomRun(room);
  roomRun.runFor(BOOT_CYCLES);
  type(&roomRun, WebRooms::typedBy(room.machine(0), "Answer the date"), ANSWER_CYCLES);
  type(&roomRun, WebRooms::typedBy(room.machine(0), "Gypsy"), ANSWER_CYCLES);
  click(&roomRun, FIND, ANSWER_CYCLES);
  click(&roomRun, FETCH, ANSWER_CYCLES);
  type(&roomRun, "cut and paste", TYPING_CYCLES);
  drag(&roomRun, WORD_START, WORD_END);
  cut(&roomRun);
  click(&roomRun, AFTER_TEXT, CLICK_CYCLES);
  paste(&roomRun);
  click(&roomRun, FILE_IT, ANSWER_CYCLES);
  CHECK(textOf(roomRun.station(0), DOCUMENT).find("and pastecut ") != std::string::npos);
}

TEST_SUITE_END();
