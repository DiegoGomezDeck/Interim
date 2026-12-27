#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoFonts.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "demos/CommittedRuns.hpp"
#include "demos/WebRooms.hpp"
#include "files/RunFolderFiles.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool      WITHOUT_PACK  = !AltoIIPROMs::present() || !AltoFonts::present() || !AltoIIDisks::builtDiabloPresent("poplar.dsk44");
static const long long MAX_CYCLES    = 200000000;
static const long long PAUSE_CYCLES  = 10000000;
static const long long ANSWER_CYCLES = 30000000;

static Room poplar() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("poplar.json", runs.text("poplar.json")));
}

static void type(CabledRoomRun* roomRun, const std::string& label) {
  roomRun->station(0).type(WebRooms::typedBy(poplar().machine(0), label));
  roomRun->runUntilTyped(0);
}

static void waitFor(CabledRoomRun* roomRun, const std::string& font, const std::string& text) {
  roomRun->runUntilShown(&roomRun->station(0), ALFontFile::read(font), text, MAX_CYCLES);
  roomRun->runFor(PAUSE_CYCLES);
}

static void checkAnswer(CabledRoomRun* roomRun, const std::string& label, const std::string& answer) {
  type(roomRun, label);
  waitFor(roomRun, AltoFonts::gacha10(), answer);
}

static void teach(CabledRoomRun* roomRun, const std::string& label) {
  type(roomRun, label);
  roomRun->runFor(ANSWER_CYCLES);
}

TEST_CASE("Poplar, in the run poplar.json, cuts a phrase, reads a date, puts a file in order and takes a number of a list with no end, as its help says, and goes back to the Executive; written to build/InterimTests/poplar.png" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  CabledRoomRun roomRun(poplar());
  waitFor(&roomRun, AltoFonts::gacha12VeryThin(), "Alto Executive/");
  checkAnswer(&roomRun, "Start Poplar", "Poplar Version 0.2 Welcomes You");
  checkAnswer(&roomRun, "Cut a phrase into words", "\"The\",\"quick\",\"brown\",\"fox\"");
  checkAnswer(&roomRun, "Put the words in order", "\"The\",\"brown\",\"fox\",\"quick\"");
  teach(&roomRun, "Say what a date is");
  checkAnswer(&roomRun, "Read a date", "Jan 23, 1978");
  type(&roomRun, "Read what is not a date");
  roomRun.runFor(ANSWER_CYCLES);
  checkAnswer(&roomRun, "See the file", "Poppy, 1978, links");
  type(&roomRun, "Count its lines");
  roomRun.runFor(ANSWER_CYCLES);
  teach(&roomRun, "Say how to turn a line round");
  checkAnswer(&roomRun, "Put the programs in order by year", "\"1980 Straw\"");
  roomRun.station(0).writeScreen("poplar.png");
  teach(&roomRun, "Describe a list with no end");
  checkAnswer(&roomRun, "See its beginning", "... more ...");
  type(&roomRun, "Take its tenth number");
  roomRun.runFor(ANSWER_CYCLES);
  type(&roomRun, "Leave Poplar");
  waitFor(&roomRun, AltoFonts::gacha12VeryThin(), "Alto Executive/");
}

TEST_SUITE_END();
