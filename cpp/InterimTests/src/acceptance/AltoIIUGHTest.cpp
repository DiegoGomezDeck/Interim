#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/CommittedRuns.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/PackFileWords.hpp"
#include "acceptance/UGHUser.hpp"
#include "acceptance/WebRooms.hpp"
#include "files/RunFolderFiles.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_PACK = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("ugh.dsk");
static const long long   BOOT_CYCLES  = 60000000;
static const long long   START_CYCLES = 80000000;
static const std::string FOLD         = "vdb";
static const std::string UNFOLD       = "vc";
static const std::string MOVE_SECTION = "ms";
static const std::string WRITE        = "wm";
static const std::string YEARS_IN_ORDER =
  "    Ethernet, in a memo by Bob Metcalfe\r"
  "  1974\r"
  "    Bravo shows the page as it will print\r"
  "  1975\r"
  "    Gypsy, with cut and paste and no modes\r"
  "  1976\r";

static Room ugh() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("ugh.json", runs.text("ugh.json")));
}

static void openTheOutline(CabledRoomRun* roomRun, UGHUser* writer, const Room& room) {
  roomRun->runFor(BOOT_CYCLES);
  roomRun->station(0).type(WebRooms::typedBy(room.machine(0), "UGH"));
  roomRun->runFor(START_CYCLES);
  writer->load("Alto.outline");
}

static std::string outlineOnThePack(CabledRoomRun* roomRun) {
  return PackFileWords::bytesOf(roomRun->station(0).pack(), "Alto.outline");
}

TEST_CASE("UGH, in the run ugh.json, folds the outline to its years, moves 1974 before 1975 with what it hides, unfolds it and writes it, as its help says" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room    room = ugh();
  CabledRoomRun roomRun(room);
  UGHUser       writer(&roomRun, &roomRun.station(0));
  openTheOutline(&roomRun, &writer, room);
  const std::string whole = writer.outline();
  writer.type(FOLD);
  writer.accept();
  roomRun.station(0).writeScreen("ugh-folded.png");
  CHECK(writer.outline() != whole);
  writer.type(UNFOLD);
  writer.accept();
  CHECK(writer.outline() == whole);
  writer.type(FOLD);
  writer.accept();
  writer.type(MOVE_SECTION);
  writer.click(UGHUser::YEAR_1974_FOLDED);
  writer.click(UGHUser::YEAR_1973);
  writer.click(UGHUser::YEAR_1973);
  writer.type(UNFOLD);
  writer.accept();
  roomRun.station(0).writeScreen("ugh-in-order.png");
  CHECK(outlineOnThePack(&roomRun).find(YEARS_IN_ORDER) == std::string::npos);
  writer.type(WRITE);
  writer.accept();
  writer.accept();
  writer.waitForTheFile();
  CHECK(outlineOnThePack(&roomRun).find(YEARS_IN_ORDER) != std::string::npos);
}

TEST_CASE("UGH, in the run ugh.json, puts the outline in order and writes it with one hand on the keyset and the other on the mouse, as its help says" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room    room = ugh();
  CabledRoomRun roomRun(room);
  UGHUser       writer(&roomRun, &roomRun.station(0));
  openTheOutline(&roomRun, &writer, room);
  writer.chords(FOLD);
  writer.acceptWithTheMouse();
  writer.chords(MOVE_SECTION);
  writer.click(UGHUser::YEAR_1974_FOLDED);
  writer.click(UGHUser::YEAR_1973);
  writer.click(UGHUser::YEAR_1973);
  writer.chords(UNFOLD);
  writer.acceptWithTheMouse();
  writer.chords(WRITE);
  writer.acceptWithTheMouse();
  writer.acceptWithTheMouse();
  writer.waitForTheFile();
  CHECK(outlineOnThePack(&roomRun).find(YEARS_IN_ORDER) != std::string::npos);
}

TEST_SUITE_END();
