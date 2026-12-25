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

static const bool      WITHOUT_LEDGER_PACKS = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("ledger.dsk") || !AltoIIDisks::goodDiabloPresent("spruce-server-1.dsk") || !AltoIIDisks::goodDiabloPresent("spruce-server-2.dsk");
static const bool      LONG_SKIPPED         = WITHOUT_LEDGER_PACKS || !LongAcceptanceTests::requested();
static const long long EXECUTIVE_CYCLES     = 80000000;
static const long long PROMPT_CYCLES        = 90000000;
static const long long ANSWER_CYCLES        = 15000000;
static const long long PAGES_CYCLES         = 200000000;
static const long long PRINTED_CYCLES       = 500000000;
static const int       SHEETS               = 9;
static const int       JANUARY_LEFT_PAGE    = 6;
static const int       EMPTY_COLUMN_ROW     = 2300;
static const int       LINES_OF_THE_PAGE    = 34;

static void typeAndWait(CabledRoomRun* roomRun, const std::string& text, long long cycles) {
  roomRun->station(0).type(text);
  roomRun->runFor(cycles);
}

static void runCommand(CabledRoomRun* roomRun, const Room& room, const std::string& label, long long cycles) {
  typeAndWait(roomRun, WebRooms::typedBy(room.machine(0), label), cycles);
}

TEST_CASE("The web's network-ledger room puts Ledger, on ledger.dsk, and the print server with its Dover on the room's cable as stations 101 and 102: Ledger makes the pages of three months from Home.data, and Empress prints them in 9 sheets with Spruce's break page; written to build/InterimTests/network-ledger-101.png, -102.png and -january.png" * doctest::skip(LONG_SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room = WebRooms::twoStationsOnTheCable("network-ledger.json");
  CabledRoomRun  roomRun(room);
  CabledStation& ledger  = roomRun.station(0);
  CabledStation& printer = roomRun.station(1);
  roomRun.runFor(EXECUTIVE_CYCLES);
  printer.type(WebRooms::typedBy(room.machine(1), "Start the print server"));
  runCommand(&roomRun, room, "Start Ledger", PROMPT_CYCLES);
  typeAndWait(&roomRun, "p", ANSWER_CYCLES);
  runCommand(&roomRun, room, "The file to read", ANSWER_CYCLES);
  runCommand(&roomRun, room, "The file to write", ANSWER_CYCLES);
  typeAndWait(&roomRun, "n", PAGES_CYCLES);
  typeAndWait(&roomRun, "q\r", EXECUTIVE_CYCLES);
  runCommand(&roomRun, room, "Print the pages", PRINTED_CYCLES);
  const std::string ledgerScreen  = ledger.writeScreen("network-ledger-101.png");
  const std::string printerScreen = printer.writeScreen("network-ledger-102.png");
  INFO(ledgerScreen);
  INFO(printerScreen);
  const PrintTray& tray = printer.session()->printTray();
  REQUIRE(tray.pages() == SHEETS);
  const UprightSheet january(tray.page(JANUARY_LEFT_PAGE));
  const std::string  januaryFile = january.writeTo("network-ledger-january.png");
  INFO(januaryFile);
  CHECK(january.barsAcross(EMPTY_COLUMN_ROW) == LINES_OF_THE_PAGE);
}

TEST_SUITE_END();
