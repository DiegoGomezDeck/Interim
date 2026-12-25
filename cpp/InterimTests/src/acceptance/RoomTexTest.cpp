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

static const bool      WITHOUT_TEX_PACKS = !AltoIIPROMs::present() || !AltoIIDisks::builtDiabloPresent("tex.dsk44") || !AltoIIDisks::goodDiabloPresent("spruce-server.dsk") || !AltoIIDisks::tridentPresent("spruce-server.dsk300");
static const bool      LONG_SKIPPED      = WITHOUT_TEX_PACKS || !LongAcceptanceTests::requested();
static const long long EXECUTIVE_CYCLES  = 80000000;
static const long long START_CYCLES      = 160000000;
static const long long PAGE_CYCLES       = 200000000;
static const long long END_CYCLES        = 100000000;
static const long long PRINTED_CYCLES    = 500000000;
static const int       PAGES             = 3;
static const int       DEMO_PAGE_LINES   = 10;
static const int       MATHEMATICS_LINES = 11;
static const int       WRITTEN_LINES     = 1;

static void typeAndWait(CabledRoomRun* roomRun, const Room& room, const std::string& command, long long cycles) {
  roomRun->station(0).type(WebRooms::typedBy(room.machine(0), command));
  roomRun->runFor(cycles);
}

TEST_CASE("The web's network-tex room puts TeX, on the pack that build-tex-pack.sh compiles, and the print server with its Dover on the room's cable as stations 101 and 102: the page of demo.tex in Times Roman, the page of math.tex in Computer Modern, a line typed at TeX and Empress print 4 sheets, the three pages from the last to the first and Spruce's break page; written to build/InterimTests/network-tex-101.png, -102.png, -demo-page.png, -mathematics-page.png and -written-page.png" * doctest::skip(LONG_SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room = WebRooms::twoStationsOnTheCable("network-tex.json");
  CabledRoomRun  roomRun(room);
  CabledStation& printer = roomRun.station(1);
  roomRun.runFor(EXECUTIVE_CYCLES);
  printer.type(WebRooms::typedBy(room.machine(1), "Start the print server"));
  typeAndWait(&roomRun, room, "Start TeX", START_CYCLES);
  typeAndWait(&roomRun, room, "Set the page in the Alto's fonts", PAGE_CYCLES);
  typeAndWait(&roomRun, room, "Set the page of mathematics", PAGE_CYCLES);
  const std::string texScreen = roomRun.station(0).writeScreen("network-tex-101.png");
  INFO(texScreen);
  typeAndWait(&roomRun, room, "Set a line of yours", PAGE_CYCLES);
  typeAndWait(&roomRun, room, "Close the document and leave", END_CYCLES);
  typeAndWait(&roomRun, room, "Send the pages to the printer", PRINTED_CYCLES);
  const std::string printerScreen = printer.writeScreen("network-tex-102.png");
  INFO(printerScreen);
  const PrintTray& tray = printer.session()->printTray();
  REQUIRE(tray.pages() == PAGES + 1);
  const UprightSheet writtenPage(tray.page(0));
  const UprightSheet mathematicsPage(tray.page(1));
  const UprightSheet demoPage(tray.page(2));
  const std::string  writtenPageFile     = writtenPage.writeTo("network-tex-written-page.png");
  const std::string  mathematicsPageFile = mathematicsPage.writeTo("network-tex-mathematics-page.png");
  const std::string  demoPageFile        = demoPage.writeTo("network-tex-demo-page.png");
  INFO(writtenPageFile);
  INFO(mathematicsPageFile);
  INFO(demoPageFile);
  CHECK(writtenPage.linesOfText() == WRITTEN_LINES);
  CHECK(mathematicsPage.linesOfText() == MATHEMATICS_LINES);
  CHECK(demoPage.linesOfText() == DEMO_PAGE_LINES);
}

TEST_SUITE_END();
