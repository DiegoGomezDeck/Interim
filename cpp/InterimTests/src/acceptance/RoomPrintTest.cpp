#include "doctest.h"

#include "Room.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/UprightSheet.hpp"
#include "acceptance/WebRooms.hpp"
#include "session/PrintTray.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool      WITHOUT_PRINT_PACKS = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("diag.dsk") || !AltoIIDisks::goodDiabloPresent("spruce-server-1.dsk") || !AltoIIDisks::goodDiabloPresent("spruce-server-2.dsk");
static const bool      LONG_SKIPPED        = WITHOUT_PRINT_PACKS || !LongAcceptanceTests::requested();
static const long long EXECUTIVE_CYCLE     = 80000000;
static const long long SERVING_CYCLE       = 140000000;
static const long long PRINTED_CYCLE       = 400000000;
static const int       MEMO_LINES          = 46;
static const int       HEADING_LINES       = 1;
static const int       BREAK_PAGE_BARS     = 12;
static const int       BARS_ONLY_ROW       = 800;

TEST_CASE("The web's network-print room puts an Alto II on diag.dsk and a print server on spruce-server-1/-2, with an Orbit and a Dover, on the room's cable as stations 101 and 102: Empress 102'#/H SysGrp.memo on 101 sends the memo to Spruce Server on 102, whose Dover prints 2 sheets, the memo's 46 lines under its heading and Spruce's break page with its 12 bars; written to build/InterimTests/network-print-101.png, network-print-102.png and network-print-sheet-1.png and -2.png (Alto Subsystems, Empress)" * doctest::skip(LONG_SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room = WebRooms::twoStationsOnTheCable("network-print.json");
  CabledRoomRun  roomRun(room);
  CabledStation& author  = roomRun.station(0);
  CabledStation& printer = roomRun.station(1);
  roomRun.runUntil(EXECUTIVE_CYCLE);
  printer.type(WebRooms::typedBy(room.machine(1), "Start the print server"));
  roomRun.runUntil(SERVING_CYCLE);
  author.type(WebRooms::typedBy(room.machine(0), "Send the memo"));
  roomRun.runUntil(PRINTED_CYCLE);
  const std::string authorScreen  = author.writeScreen("network-print-101.png");
  const std::string printerScreen = printer.writeScreen("network-print-102.png");
  INFO(authorScreen);
  INFO(printerScreen);
  const PrintTray& tray = printer.session()->printTray();
  REQUIRE(tray.pages() == 2);
  const UprightSheet memo(tray.page(0));
  const UprightSheet breakPage(tray.page(1));
  const std::string  memoFile      = memo.writeTo("network-print-sheet-1.png");
  const std::string  breakPageFile = breakPage.writeTo("network-print-sheet-2.png");
  INFO(memoFile);
  INFO(breakPageFile);
  CHECK(memo.linesOfText() == HEADING_LINES + MEMO_LINES);
  CHECK(breakPage.barsAcross(BARS_ONLY_ROW) == BREAK_PAGE_BARS);
}

TEST_SUITE_END();
