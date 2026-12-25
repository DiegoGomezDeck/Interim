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
#include "acceptance/UprightSheet.hpp"
#include "acceptance/WebRooms.hpp"
#include "files/RunFolderFiles.hpp"
#include "input/AltoKey.hpp"
#include "session/PrintTray.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_PACK       = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("font-sampler.dsk");
static const long long   BOOT_CYCLES        = 90000000;
static const long long   FIRST_START_CYCLES = 700000000;
static const long long   ANSWER_CYCLES      = 10000000;
static const long long   FILE_NAME_CYCLES   = 40000000;
static const long long   KEY_CYCLES         = 3000000;
static const long long   HARDCOPY_CYCLES    = 200000000;
static const long long   QUIT_CYCLES        = 60000000;
static const long long   OUR_PAGE_CYCLES    = 500000000;
static const long long   INTRO_CYCLES       = 1200000000;
static const int         OUR_LINES          = 14;
static const int         OUR_SHEETS         = 2;
static const int         INTRO_SHEETS       = 7;
static const int         BREAK_PAGE_BARS    = 12;
static const int         BARS_ONLY_ROW      = 800;
static const ScreenArea  LAST_LINE          = { 48, 505, 200, 25 };

static Room fontSampler() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("font-sampler.json", runs.text("font-sampler.json")));
}

static void typeAndWait(CabledRoomRun* roomRun, const std::string& text, long long cycles) {
  roomRun->station(0).type(text);
  roomRun->runFor(cycles);
}

static void pressESC(CabledRoomRun* roomRun) {
  InputPacer* pacer = roomRun->station(0).session()->input()->pacer();
  pacer->keyDown(AltoKey::ESC);
  roomRun->runFor(KEY_CYCLES);
  pacer->keyUp(AltoKey::ESC);
  roomRun->runFor(ANSWER_CYCLES);
}

static void hardcopyToFile(CabledRoomRun* roomRun, const std::string& file) {
  typeAndWait(roomRun, "h", ANSWER_CYCLES);
  typeAndWait(roomRun, "f", ANSWER_CYCLES);
  typeAndWait(roomRun, file, FILE_NAME_CYCLES);
  pressESC(roomRun);
  typeAndWait(roomRun, "\r", HARDCOPY_CYCLES);
}

static bool isBlank(const std::string& ink) {
  return ink.find('#') == std::string::npos;
}

TEST_CASE("The run font-sampler.json shows in Bravo a document with a line in each of ten fonts, prints it on the Dover with those fonts, and prints the first part of PARC's own font sampler, as its help says; written to build/InterimTests/font-sampler-screen.png and font-sampler-sheet.png" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room       room = fontSampler();
  CabledRoomRun    roomRun(room);
  CabledStation&   alto = roomRun.station(0);
  const PrintTray& tray = alto.session()->printTray();
  roomRun.runFor(BOOT_CYCLES);
  typeAndWait(&roomRun, WebRooms::typedBy(room.machine(0), "Our page in Bravo"), FIRST_START_CYCLES);
  alto.writeScreen("font-sampler-screen.png");
  CHECK_FALSE(isBlank(alto.ink(LAST_LINE)));
  hardcopyToFile(&roomRun, "Fonts.press");
  typeAndWait(&roomRun, "q", ANSWER_CYCLES);
  typeAndWait(&roomRun, "\r", QUIT_CYCLES);
  typeAndWait(&roomRun, WebRooms::typedBy(room.machine(0), "Print our page"), OUR_PAGE_CYCLES);
  REQUIRE(tray.pages() == OUR_SHEETS);
  const UprightSheet ourPage(tray.page(0));
  ourPage.writeTo("font-sampler-sheet.png");
  CHECK(ourPage.linesOfText() == OUR_LINES);
  typeAndWait(&roomRun, WebRooms::typedBy(room.machine(0), "Print A Font Sampler"), INTRO_CYCLES);
  REQUIRE(tray.pages() == OUR_SHEETS + INTRO_SHEETS);
  CHECK(UprightSheet(tray.page(OUR_SHEETS + INTRO_SHEETS - 1)).barsAcross(BARS_ONLY_ROW) == BREAK_PAGE_BARS);
}

TEST_SUITE_END();
