#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoFonts.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "demos/CommittedRuns.hpp"
#include "demos/WebRooms.hpp"
#include "files/PackFileWords.hpp"
#include "files/RunFolderFiles.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_PACK  = !AltoIIPROMs::present() || !AltoFonts::present() || !AltoIIDisks::goodDiabloPresent("blackjack.dsk");
static const long long   MAX_CYCLES    = 300000000;
static const long long   PAUSE_CYCLES  = 10000000;
static const long long   DEAL_CYCLES   = 60000000;
static const long long   DEALER_CYCLES = 3000000;
static const ScreenArea  DEALER_S_BACK = { 84, 120, 64, 80 };

static Room blackJack() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("blackjack.json", runs.text("blackjack.json")));
}

static ALFont executiveFont(const CabledStation& alto) {
  return ALFont(PackFileWords::of(alto.pack(), "SysFont.Al"));
}

static ALFont fontOfTheGame() {
  return ALFontFile::read(AltoFonts::clarity14());
}

static void answer(CabledRoomRun* roomRun, const std::string& question, const std::string& keys) {
  CabledStation& alto = roomRun->station(0);
  roomRun->runUntilShown(&alto, fontOfTheGame(), question, MAX_CYCLES);
  roomRun->runFor(PAUSE_CYCLES);
  alto.type(keys);
}

TEST_CASE("BlackJack, in the run blackjack.json, asks its questions, takes a bet, deals and goes back to the Executive from its menu, as its help says" * doctest::skip(WITHOUT_PACK)) {
  CabledRoomRun  roomRun(blackJack());
  CabledStation& alto = roomRun.station(0);
  roomRun.runUntilShown(&alto, executiveFont(alto), "Alto Executive/", MAX_CYCLES);
  roomRun.runFor(PAUSE_CYCLES);
  alto.type(WebRooms::typedBy(blackJack().machine(0), "BlackJack"));
  answer(&roomRun, "Do You Need Instructions?", "n");
  answer(&roomRun, "Do you wish to Play Ten Count Strategy?", "n");
  answer(&roomRun, "Allow Insurance?", "\r");
  answer(&roomRun, "Number of Hands", "\r");
  roomRun.runUntilShown(&alto, fontOfTheGame(), "PLACE BETS", MAX_CYCLES);
  roomRun.runUntilShown(&alto, fontOfTheGame(), "[$200]", MAX_CYCLES);
  roomRun.runFor(PAUSE_CYCLES);
  const std::string emptyTable = alto.ink(DEALER_S_BACK);
  alto.type("\r");
  roomRun.runFor(DEAL_CYCLES);
  alto.writeScreen("blackjack.png");
  CHECK(alto.ink(DEALER_S_BACK) != emptyTable);
  alto.type("\r");
  roomRun.runFor(DEALER_CYCLES);
  alto.type("x");
  answer(&roomRun, "??", "q\r");
  roomRun.runUntilShown(&alto, executiveFont(alto), "Alto Executive/", MAX_CYCLES);
}

TEST_SUITE_END();
