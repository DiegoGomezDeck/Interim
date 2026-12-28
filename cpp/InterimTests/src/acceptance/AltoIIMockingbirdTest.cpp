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
#include "files/PackFileWords.hpp"
#include "files/RunFolderFiles.hpp"
#include "input/AltoKey.hpp"
#include "input/InputPacer.hpp"
#include "input/MouseButton.hpp"
#include "press/PressFile.hpp"
#include "press/PressFont.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"

#include <algorithm>
#include <string>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_PACK = !AltoIIPROMs::present() || !AltoFonts::present() || !AltoIIDisks::builtDiabloPresent("mockingbird.dsk44");
static const long long   MAX_CYCLES   = 200000000;
static const long long   PAUSE_CYCLES = 10000000;
static const long long   PRESS_CYCLES = 6000000;
static const long long   SCORE_CYCLES = 700000000;
static const long long   DRAW_CYCLES  = 300000000;
static const long long   GREY_CYCLES  = 60000000;
static const long long   LOOK_CYCLES  = 500000000;
static const long long   PRINT_CYCLES = 900000000;
static const ScreenPoint NOTE         = { 166, 146 };
static const ScreenPoint PRINT        = { 230, 55 };
static const ScreenPoint QUIT         = { 315, 55 };
static const ScreenPoint CLEAR_PLACE  = { 300, 280 };
static const ScreenArea  NOTE_HEAD    = { 168, 144, 5, 2 };

static Room mockingbird() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("mockingbird.json", runs.text("mockingbird.json")));
}

static void pressESC(CabledRoomRun* roomRun) {
  InputPacer* pacer = roomRun->station(0).session()->input()->pacer();
  pacer->keyDown(AltoKey::ESC);
  roomRun->runFor(PRESS_CYCLES);
  pacer->keyUp(AltoKey::ESC);
  roomRun->runFor(DRAW_CYCLES);
}

static void holdRedOn(CabledRoomRun* roomRun, const ScreenPoint& point) {
  CabledStation& alto = roomRun->station(0);
  alto.moveMouseTo(point);
  roomRun->runFor(PRESS_CYCLES);
  alto.press(MouseButton::RED);
  roomRun->runFor(PRESS_CYCLES);
  alto.release(MouseButton::RED);
  roomRun->runFor(GREY_CYCLES);
}

static bool hasMusicFont(const PressFile& file) {
  const std::vector<PressFont> fonts = file.fonts();
  return std::any_of(fonts.begin(), fonts.end(), [](const PressFont& font) { return font.family == "MOCKINGBIRD"; });
}

static bool isAll(char dot, const std::string& ink) {
  return ink.find_first_not_of(dot) == std::string::npos;
}

TEST_CASE("Mockingbird, in the run mockingbird.json, opens the score of the ball game, makes a quarter note a half note and, after a confirmation, goes back to the Executive, as its help says" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room  = mockingbird();
  const ALFont   gacha = ALFontFile::read(AltoFonts::gacha12VeryThin());
  CabledRoomRun  roomRun(room);
  CabledStation& alto  = roomRun.station(0);
  roomRun.runUntilShown(&alto, gacha, "Alto Executive/", MAX_CYCLES);
  roomRun.runFor(PAUSE_CYCLES);
  alto.type(WebRooms::typedBy(room.machine(0), "Start Mockingbird"));
  roomRun.runFor(SCORE_CYCLES);
  pressESC(&roomRun);
  alto.writeScreen("mockingbird-score.png");
  REQUIRE(isAll('#', alto.ink(NOTE_HEAD)));
  holdRedOn(&roomRun, NOTE);
  alto.moveMouseTo(CLEAR_PLACE);
  alto.type("2");
  roomRun.runFor(DRAW_CYCLES);
  pressESC(&roomRun);
  alto.writeScreen("mockingbird-half-note.png");
  CHECK_FALSE(isAll('#', alto.ink(NOTE_HEAD)));
  holdRedOn(&roomRun, QUIT);
  alto.type("\r");
  roomRun.runUntilShown(&alto, gacha, "Alto Executive/", MAX_CYCLES);
}

TEST_CASE("Mockingbird, in the run mockingbird.json, writes the ball game as a page of music in the file music.press, in the look of the printed page, as its help says; written to build/InterimTests/mockingbird-printed.png" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room  = mockingbird();
  const ALFont   gacha = ALFontFile::read(AltoFonts::gacha12VeryThin());
  CabledRoomRun  roomRun(room);
  CabledStation& alto  = roomRun.station(0);
  roomRun.runUntilShown(&alto, gacha, "Alto Executive/", MAX_CYCLES);
  roomRun.runFor(PAUSE_CYCLES);
  alto.type(WebRooms::typedBy(room.machine(0), "Start Mockingbird"));
  roomRun.runFor(SCORE_CYCLES);
  pressESC(&roomRun);
  alto.type("lh");
  roomRun.runFor(LOOK_CYCLES);
  holdRedOn(&roomRun, PRINT);
  roomRun.runFor(PRINT_CYCLES);
  alto.writeScreen("mockingbird-printed.png");
  const PressFile music(PackFileWords::of(alto.pack(), "music.press"));
  REQUIRE(music.isPress());
  CHECK(music.pages().size() == 1);
  CHECK(hasMusicFont(music));
}

TEST_SUITE_END();
