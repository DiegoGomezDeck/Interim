#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoFonts.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/CommittedRuns.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/WebRooms.hpp"
#include "files/RunFolderFiles.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"
#include "screen/ScreenText.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_PACK = !AltoIIPROMs::present() || !AltoFonts::present() || !AltoIIDisks::goodDiabloPresent("crumple.dsk");
static const long long   MAX_CYCLES   = 200000000;
static const long long   PAUSE_CYCLES = 10000000;
static const int         MAX_PAUSES   = 20;
static const std::string KEY          = "alto-1973";
static const std::string WRONG_KEY    = "alto-1974";

static Room crumple() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("crumple.json", runs.text("crumple.json")));
}

static void typeAndSee(CabledRoomRun* roomRun, const ALFont& font, const std::string& typed, const std::string& shown) {
  CabledStation&   alto = roomRun->station(0);
  const ScreenText screen(alto.frameBuffer(), font);
  alto.type(typed);
  for (int pause = 0; pause < MAX_PAUSES && !screen.shows(shown) && !screen.showsInverse(shown); pause++) {
    roomRun->runFor(PAUSE_CYCLES);
  }
  INFO("no \"" << shown << "\" on the screen after \"" << typed << "\"");
  REQUIRE((screen.shows(shown) || screen.showsInverse(shown)));
  roomRun->runFor(PAUSE_CYCLES);
}

TEST_CASE("Crumple, in the run crumple.json, locks the letter with a key, is sorry when it gets another one, and gives the letter back with its own, as its help says" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room        room   = crumple();
  const ALFont      gacha  = ALFontFile::read(AltoFonts::gacha12VeryThin());
  const std::string open   = WebRooms::typedBy(room.machine(0), "Open the locked letter");
  CabledRoomRun     roomRun(room);
  CabledStation&    alto   = roomRun.station(0);
  roomRun.runUntilShown(&alto, gacha, "Alto Executive/", MAX_CYCLES);
  roomRun.runFor(PAUSE_CYCLES);
  typeAndSee(&roomRun, gacha, WebRooms::typedBy(room.machine(0), "Lock it with a key"), "ENCRYPTION?");
  typeAndSee(&roomRun, gacha, "\r", "9-character cypher key:");
  typeAndSee(&roomRun, gacha, KEY, "Secret.txt-CY");
  typeAndSee(&roomRun, gacha, "\r", "Exit from programme Crumple");
  typeAndSee(&roomRun, gacha, WebRooms::typedBy(room.machine(0), "Delete the original"), "File Secret.txt deleted.");
  typeAndSee(&roomRun, gacha, open, "9-character cypher key:");
  typeAndSee(&roomRun, gacha, WRONG_KEY, "HOW SORRY I AM");
  alto.writeScreen("crumple-sorry.png");
  typeAndSee(&roomRun, gacha, open, "9-character cypher key:");
  typeAndSee(&roomRun, gacha, KEY, "successfully un-crumpled");
  alto.writeScreen("crumple-back.png");
}

TEST_SUITE_END();
