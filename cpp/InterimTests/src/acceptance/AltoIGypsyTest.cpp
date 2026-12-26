#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/ScreenArea.hpp"
#include "acceptance/ScreenPoint.hpp"
#include "acceptance/UprightSheet.hpp"
#include "demos/CommittedRuns.hpp"
#include "demos/WebRooms.hpp"
#include "files/PackFileWords.hpp"
#include "files/RunFolderFiles.hpp"
#include "input/AltoKey.hpp"
#include "input/MouseButton.hpp"
#include "session/PrintTray.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_PACK     = !AltoIPROMs::present() || !AltoIIDisks::goodDiabloPresent("gypsy.dsk");
static const long long   BOOT_CYCLES      = 60000000;
static const long long   ANSWER_CYCLES    = 100000000;
static const long long   CLICK_CYCLES     = 3000000;
static const long long   DOUBLE_CYCLES    = 500000;
static const long long   TYPING_CYCLES    = 20000000;
static const ScreenPoint FIND             = { 34, 224 };
static const ScreenPoint FETCH            = { 34, 140 };
static const ScreenPoint WORD_START       = { 24, 99 };
static const ScreenPoint WORD_END         = { 50, 99 };
static const ScreenPoint AFTER_TEXT       = { 200, 99 };
static const ScreenPoint FILE_IT          = { 432, 66 };
static const ScreenPoint SECOND_WORD      = { 73, 99 };
static const ScreenPoint THIRD_WORD       = { 119, 99 };
static const ScreenPoint PRINTER          = { 432, 66 };
static const ScreenPoint START            = { 432, 66 };
static const ScreenPoint BOLD_START       = { 50, 99 };
static const ScreenPoint BOLD_END         = { 76, 99 };
static const ScreenPoint IN_SECOND_WORD   = { 58, 99 };
static const ScreenPoint UNDER_TEXT       = { 200, 150 };
static const ScreenPoint MISCELLANEOUS    = { 34, 182 };
static const ScreenPoint FETCH_EMPTY      = { 100, 155 };
static const long long   PRINT_CYCLES     = 200000000;
static const std::string DOCUMENT         = "gypsy-s2-v0.file";
static const ScreenArea  SECOND_WORD_AREA = { 58, 100, 26, 12 };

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

static void doubleClick(CabledRoomRun* roomRun, MouseButton button, const ScreenPoint& point) {
  CabledStation& alto = roomRun->station(0);
  alto.moveMouseTo(point);
  roomRun->runFor(CLICK_CYCLES);
  for (int click = 0; click < 2; click++) {
    alto.press(button);
    roomRun->runFor(DOUBLE_CYCLES);
    alto.release(button);
    roomRun->runFor(DOUBLE_CYCLES);
  }
  roomRun->runFor(TYPING_CYCLES);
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

static void typeWithCTRL(CabledRoomRun* roomRun, AltoKey key) {
  InputPacer* pacer = roomRun->station(0).session()->input()->pacer();
  pacer->keyDown(AltoKey::CTRL);
  roomRun->runFor(CLICK_CYCLES);
  pacer->keyDown(key);
  roomRun->runFor(CLICK_CYCLES);
  pacer->keyUp(key);
  roomRun->runFor(CLICK_CYCLES);
  pacer->keyUp(AltoKey::CTRL);
  roomRun->runFor(TYPING_CYCLES);
}

static void embolden(CabledRoomRun* roomRun) {
  typeWithCTRL(roomRun, AltoKey::B);
}

static void openGypsy(CabledRoomRun* roomRun, const Room& room) {
  roomRun->runFor(BOOT_CYCLES);
  type(roomRun, WebRooms::typedBy(room.machine(0), "Answer the date"), ANSWER_CYCLES);
  type(roomRun, WebRooms::typedBy(room.machine(0), "Gypsy"), ANSWER_CYCLES);
}

static std::string secondWordEmboldened(CabledRoomRun* roomRun) {
  drag(roomRun, BOLD_START, BOLD_END);
  embolden(roomRun);
  click(roomRun, UNDER_TEXT, CLICK_CYCLES);
  return roomRun->station(0).ink(SECOND_WORD_AREA);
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
  openGypsy(&roomRun, room);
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

TEST_CASE("Gypsy makes a word bold with Ctrl+B in the empty text document, as its help says" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room    room = gypsy();
  CabledRoomRun roomRun(room);
  openGypsy(&roomRun, room);
  click(&roomRun, FIND, ANSWER_CYCLES);
  click(&roomRun, FETCH, ANSWER_CYCLES);
  type(&roomRun, "cut and paste", TYPING_CYCLES);
  const std::string plain = roomRun.station(0).ink(SECOND_WORD_AREA);
  CHECK(secondWordEmboldened(&roomRun) != plain);
}

TEST_CASE("Gypsy takes a whole word with a double click of YELLOW, and not of RED, as its help says" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room    room = gypsy();
  CabledRoomRun roomRun(room);
  openGypsy(&roomRun, room);
  click(&roomRun, FIND, ANSWER_CYCLES);
  click(&roomRun, FETCH, ANSWER_CYCLES);
  type(&roomRun, "cut and paste", TYPING_CYCLES);
  doubleClick(&roomRun, MouseButton::RED, IN_SECOND_WORD);
  cut(&roomRun);
  click(&roomRun, FILE_IT, ANSWER_CYCLES);
  CHECK(textOf(roomRun.station(0), DOCUMENT).find("cut and paste") != std::string::npos);
  doubleClick(&roomRun, MouseButton::YELLOW, IN_SECOND_WORD);
  cut(&roomRun);
  click(&roomRun, FILE_IT, ANSWER_CYCLES);
  CHECK(textOf(roomRun.station(0), DOCUMENT).find("cut  paste") != std::string::npos);
}

TEST_CASE("Gypsy takes no bold in the unformatted document of its miscellaneous folder until Ctrl+F, as its help says" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room    room = gypsy();
  CabledRoomRun roomRun(room);
  openGypsy(&roomRun, room);
  click(&roomRun, MISCELLANEOUS, ANSWER_CYCLES);
  click(&roomRun, FETCH_EMPTY, ANSWER_CYCLES);
  type(&roomRun, "cut and paste", TYPING_CYCLES);
  const std::string plain = roomRun.station(0).ink(SECOND_WORD_AREA);
  CHECK(secondWordEmboldened(&roomRun) == plain);
  typeWithCTRL(&roomRun, AltoKey::F);
  CHECK(secondWordEmboldened(&roomRun) != plain);
}

TEST_CASE("Gypsy, in the run gypsy.json, prints its document from its Printer menu on the HyType in the Alto's utility port: one sheet, with the two lines written; written to build/InterimTests/gypsy-print-screen.png and gypsy-print-sheet.png" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room    room = gypsy();
  CabledRoomRun roomRun(room);
  openGypsy(&roomRun, room);
  click(&roomRun, FIND, ANSWER_CYCLES);
  click(&roomRun, FETCH, ANSWER_CYCLES);
  type(&roomRun, "Gypsy prints this on a HyType,\rat 10 characters to the inch.", 2 * TYPING_CYCLES);
  drag(&roomRun, SECOND_WORD, THIRD_WORD);
  embolden(&roomRun);
  click(&roomRun, FILE_IT, ANSWER_CYCLES);
  click(&roomRun, PRINTER, ANSWER_CYCLES);
  click(&roomRun, START, PRINT_CYCLES);
  const PrintTray&  tray   = roomRun.station(0).session()->printTray();
  const std::string screen = roomRun.station(0).writeScreen("gypsy-print-screen.png");
  INFO(screen);
  REQUIRE(tray.pages() == 1);
  const UprightSheet sheet(tray.page(0));
  const std::string  file = sheet.writeTo("gypsy-print-sheet.png");
  INFO(file);
  CHECK(sheet.linesOfText() == 2);
}

TEST_SUITE_END();
