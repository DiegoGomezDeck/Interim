#include "doctest.h"

#include "Room.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/UprightSheet.hpp"
#include "acceptance/WebRooms.hpp"
#include "input/AltoKey.hpp"
#include "session/PrintTray.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_BRAVO_PRINT_PACKS = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("nonprog.dsk") || !AltoIIDisks::goodDiabloPresent("spruce-server-1.dsk") || !AltoIIDisks::goodDiabloPresent("spruce-server-2.dsk");
static const bool        LONG_SKIPPED              = WITHOUT_BRAVO_PRINT_PACKS || !LongAcceptanceTests::requested();
static const long long   EXECUTIVE_CYCLES          = 80000000;
static const long long   READY_CYCLES              = 160000000;
static const long long   ANSWER_CYCLES             = 10000000;
static const long long   INSERT_CYCLES             = 40000000;
static const long long   KEY_CYCLES                = 3000000;
static const long long   PRINTED_CYCLES            = 320000000;
static const std::string WRITTEN_LINE              = "Printed with Interim\r";
static const int         MANUAL_PAGES              = 4;
static const int         FIRST_PAGE_LINES          = 18;
static const int         BREAK_PAGE_BARS           = 12;
static const int         BARS_ONLY_ROW             = 800;

static void typeAndWait(CabledRoomRun* roomRun, const std::string& text, long long cycles) {
  roomRun->station(0).type(text);
  roomRun->runFor(cycles);
}

static void pressESC(CabledRoomRun* roomRun, long long cycles) {
  InputPacer* pacer = roomRun->station(0).session()->input()->pacer();
  pacer->keyDown(AltoKey::ESC);
  roomRun->runFor(KEY_CYCLES);
  pacer->keyUp(AltoKey::ESC);
  roomRun->runFor(cycles);
}

static void insertLine(CabledRoomRun* roomRun, const std::string& line) {
  typeAndWait(roomRun, "i", ANSWER_CYCLES);
  typeAndWait(roomRun, line, INSERT_CYCLES);
  pressESC(roomRun, INSERT_CYCLES);
}

static void sendHardcopyTo(CabledRoomRun* roomRun, const std::string& printer) {
  typeAndWait(roomRun, "h", ANSWER_CYCLES);
  typeAndWait(roomRun, "@", ANSWER_CYCLES);
  typeAndWait(roomRun, printer, ANSWER_CYCLES);
  pressESC(roomRun, ANSWER_CYCLES);
  typeAndWait(roomRun, "\r", PRINTED_CYCLES);
}

TEST_CASE("The web's network-bravo-print room puts Bravo, on nonprog.dsk, and the print server with its Dover on the room's cable as stations 101 and 102: a line inserted in Bravo's manual and Hardcopy @ 102# print 5 sheets, the 4 pages from the last to the first, which has one line more, and Spruce's break page; written to build/InterimTests/network-bravo-print-101.png, -102.png, -first-page.png and -break-page.png (Bravo manual, 2.3 Filing and Hardcopy)" * doctest::skip(LONG_SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room = WebRooms::twoStationsOnTheCable("network-bravo-print.json");
  CabledRoomRun  roomRun(room);
  CabledStation& writer  = roomRun.station(0);
  CabledStation& printer = roomRun.station(1);
  roomRun.runFor(EXECUTIVE_CYCLES);
  printer.type(WebRooms::typedBy(room.machine(1), "Start the print server"));
  typeAndWait(&roomRun, WebRooms::typedBy(room.machine(0), "Open Bravo's manual in Bravo"), READY_CYCLES);
  insertLine(&roomRun, WRITTEN_LINE);
  sendHardcopyTo(&roomRun, "102#");
  const std::string writerScreen  = writer.writeScreen("network-bravo-print-101.png");
  const std::string printerScreen = printer.writeScreen("network-bravo-print-102.png");
  INFO(writerScreen);
  INFO(printerScreen);
  const PrintTray& tray = printer.session()->printTray();
  REQUIRE(tray.pages() == MANUAL_PAGES + 1);
  const UprightSheet firstPage(tray.page(MANUAL_PAGES - 1));
  const UprightSheet breakPage(tray.page(MANUAL_PAGES));
  const std::string  firstPageFile = firstPage.writeTo("network-bravo-print-first-page.png");
  const std::string  breakPageFile = breakPage.writeTo("network-bravo-print-break-page.png");
  INFO(firstPageFile);
  INFO(breakPageFile);
  CHECK(firstPage.linesOfText() == FIRST_PAGE_LINES + 1);
  CHECK(breakPage.barsAcross(BARS_ONLY_ROW) == BREAK_PAGE_BARS);
}

TEST_SUITE_END();
