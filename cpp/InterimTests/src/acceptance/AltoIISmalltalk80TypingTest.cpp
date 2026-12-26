#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoFonts.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/ScreenPoint.hpp"
#include "demos/CommittedRuns.hpp"
#include "demos/WebRooms.hpp"
#include "files/RunFolderFiles.hpp"
#include "input/MouseButton.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"
#include "screen/ScreenText.hpp"

#include <string>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const bool                     WITHOUT_MASTSTLK    = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("maststlk.dsk") || !AltoFonts::present();
static const long long                EXECUTIVE_CYCLE     = 60000000;
static const long long                SMALLTALK_80_CYCLES = 210000000;
static const long long                MOUSE_CYCLES        = 20000000;
static const long long                CLICK_CYCLES        = 5000000;
static const long long                TYPING_CYCLES       = 160000000;
static const ScreenPoint              CODE_PANE           = { 300, 420 };
static const std::vector<std::string> LINES               = { "abcdefghijklmnopqrstuv xyz0123456789", "the quick red fox jumps over the lazy dog", "all the letters (3+4)*2 (HELLO, Alto)" };

static Room smalltalk80() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("st80-maststlk.json", runs.text("st80-maststlk.json")));
}

static void clickRedOn(CabledRoomRun* roomRun, const ScreenPoint& point) {
  roomRun->station(0).moveMouseTo(point);
  roomRun->runFor(MOUSE_CYCLES);
  roomRun->station(0).click(MouseButton::RED);
  roomRun->runFor(CLICK_CYCLES);
}

TEST_CASE("The run st80-maststlk.json shows every letter of three lines pasted at once into Smalltalk-80, which reads the keyboard up to five fields apart; written to build/InterimTests/smalltalk-80-typing.png" * doctest::skip(WITHOUT_MASTSTLK) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const ALFont     cream10 = ALFontFile::read(AltoFonts::cream10());
  const Room       room    = smalltalk80();
  CabledRoomRun    roomRun(room);
  CabledStation&   station = roomRun.station(0);
  const ScreenText screen(station.frameBuffer(), cream10);
  roomRun.runUntil(EXECUTIVE_CYCLE);
  station.type(WebRooms::typedBy(room.machine(0), "Start Smalltalk-80"));
  roomRun.runFor(SMALLTALK_80_CYCLES);
  clickRedOn(&roomRun, CODE_PANE);
  clickRedOn(&roomRun, CODE_PANE);
  station.type("\r");
  for (const std::string& line : LINES) {
    station.type(line + "\r");
  }
  roomRun.runFor(TYPING_CYCLES);
  const std::string png = station.writeScreen("smalltalk-80-typing.png");
  INFO(png);
  for (const std::string& line : LINES) {
    CAPTURE(line);
    CHECK(screen.shows(line));
  }
}

TEST_SUITE_END();
