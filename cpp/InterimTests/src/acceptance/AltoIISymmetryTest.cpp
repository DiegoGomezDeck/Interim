#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/UprightSheet.hpp"
#include "demos/CommittedRuns.hpp"
#include "demos/WebRooms.hpp"
#include "files/RunFolderFiles.hpp"
#include "session/PrintTray.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_PACK           = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("symmetry.dsk");
static const long long   BOOT_CYCLES            = 90000000;
static const long long   PAGE_CYCLES            = 330000000;
static const long long   TWELVE_GROUPS_CYCLES   = 3850000000LL;
static const int         SHEETS_OF_A_PAGE       = 2;
static const int         SHEETS_OF_TWELVE_PAGES = 24;
static const int         BREAK_PAGE_BARS        = 12;
static const int         BARS_ONLY_ROW          = 1000;

static Room symmetry() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("symmetry.json", runs.text("symmetry.json")));
}

static void runCommand(CabledRoomRun* roomRun, const Room& room, const std::string& label, long long cycles) {
  roomRun->station(0).type(WebRooms::typedBy(room.machine(0), label));
  roomRun->runFor(cycles);
}

static bool isBreakPage(const PrintTray& tray, int page) {
  return UprightSheet(tray.page(page)).barsAcross(BARS_ONLY_ROW) == BREAK_PAGE_BARS;
}

static void checkEachPageHasItsBreakPage(const PrintTray& tray, int firstPage) {
  for (int page = firstPage; page < tray.pages(); page += SHEETS_OF_A_PAGE) {
    CAPTURE(page);
    CHECK_FALSE(isBreakPage(tray, page));
    CHECK(isBreakPage(tray, page + 1));
  }
}

TEST_CASE("The run symmetry.json prints on the Dover the legend, a pattern and one in two colors, and then the twelve groups with one command file, as its help says; the patterns are written to build/InterimTests/symmetry-p4m.png and symmetry-p4-a.png" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room       room = symmetry();
  CabledRoomRun    roomRun(room);
  const PrintTray& tray = roomRun.station(0).session()->printTray();
  roomRun.runFor(BOOT_CYCLES);
  runCommand(&roomRun, room, "Print the legend", PAGE_CYCLES);
  REQUIRE(tray.pages() == SHEETS_OF_A_PAGE);
  runCommand(&roomRun, room, "Print a pattern", PAGE_CYCLES);
  REQUIRE(tray.pages() == 2 * SHEETS_OF_A_PAGE);
  UprightSheet(tray.page(SHEETS_OF_A_PAGE)).writeTo("symmetry-p4m.png");
  runCommand(&roomRun, room, "Print one in two colors", PAGE_CYCLES);
  REQUIRE(tray.pages() == 3 * SHEETS_OF_A_PAGE);
  UprightSheet(tray.page(2 * SHEETS_OF_A_PAGE)).writeTo("symmetry-p4-a.png");
  const int sheetsBeforeTheGroups = tray.pages();
  runCommand(&roomRun, room, "Print the twelve groups", TWELVE_GROUPS_CYCLES);
  REQUIRE(tray.pages() == sheetsBeforeTheGroups + SHEETS_OF_TWELVE_PAGES);
  checkEachPageHasItsBreakPage(tray, 0);
}

TEST_SUITE_END();
