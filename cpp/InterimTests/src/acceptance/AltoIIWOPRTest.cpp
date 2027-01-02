#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoFonts.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/ScreenArea.hpp"
#include "demos/CommittedRuns.hpp"
#include "demos/WebRooms.hpp"
#include "fakes/AudioSinkSpy.hpp"
#include "files/PackFileWords.hpp"
#include "files/RunFolderFiles.hpp"
#include "screen/ALFont.hpp"
#include "screen/ScreenText.hpp"

#include <cstddef>
#include <set>
#include <string>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_PACK      = !AltoIIPROMs::present() || !AltoFonts::present() || !AltoIIDisks::builtDiabloPresent("wopr.dsk");
static const long long   MAX_CYCLES        = 300000000;
static const long long   PAUSE_CYCLES      = 10000000;
static const long long   LEARNING_CYCLES   = 2000000000;
static const long long   POLL_CYCLES       = 1000000;
static const long long   CYCLES_PER_SECOND = 5880000;
static const long long   SILENCE_CYCLES    = CYCLES_PER_SECOND / 20;
static const long long   FIRST_MOVES       = 4 * CYCLES_PER_SECOND;
static const ScreenArea  WHOLE_SCREEN      = { 0, 0, 606, 808 };
static const std::string TITLE             = "An Alto that teaches itself tic-tac-toe";

static Room wopr() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("wopr.json", runs.text("wopr.json")));
}

static ALFont executiveFont(const CabledStation& alto) {
  return ALFont(PackFileWords::of(alto.pack(), "SysFont.Al"));
}

static void runUntilWOPRSays(CabledRoomRun* roomRun, const std::string& text, long long maxCycles) {
  CabledStation&   alto = roomRun->station(0);
  const ALFont     font = executiveFont(alto);
  const ScreenText screen(alto.frameBuffer(), font);
  for (long long cycles = 0; !screen.showsInverse(text) && cycles < maxCycles; cycles += POLL_CYCLES) {
    roomRun->runFor(POLL_CYCLES);
  }
  INFO("WOPR does not say \"" << text << "\"");
  REQUIRE(screen.showsInverse(text));
}

static void start(CabledRoomRun* roomRun) {
  CabledStation& alto = roomRun->station(0);
  roomRun->runUntilShown(&alto, executiveFont(alto), "Alto Executive/", MAX_CYCLES);
  roomRun->runFor(PAUSE_CYCLES);
  alto.type(WebRooms::typedBy(wopr().machine(0), "Start WOPR"));
  runUntilWOPRSays(roomRun, TITLE, MAX_CYCLES);
}

static void quit(CabledRoomRun* roomRun) {
  CabledStation& alto = roomRun->station(0);
  alto.type("q");
  roomRun->runUntilShown(&alto, executiveFont(alto), "Alto Executive/", MAX_CYCLES);
}

static int hundredsOfHertz(std::size_t pushes, long long cycles) {
  return static_cast<int>(CYCLES_PER_SECOND * static_cast<long long>(pushes) / 2 / cycles / 100);
}

static std::set<int> pitchesIn(const AudioSinkSpy& sound) {
  const std::vector<long long>& cycles = sound.cycles();
  std::set<int>                 pitches;
  std::size_t                   first = 0;
  for (std::size_t index = 1; index < cycles.size(); index++) {
    if (cycles[index] - cycles[index - 1] > SILENCE_CYCLES) {
      pitches.insert(hundredsOfHertz(index - 1 - first, cycles[index - 1] - cycles[first]));
      first = index;
    }
  }
  return pitches;
}

TEST_CASE("WOPR, in the run wopr.json, plays alone and sounds with a tone for X and a lower one for O, as its help says" * doctest::skip(WITHOUT_PACK)) {
  CabledRoomRun roomRun(wopr());
  AudioSinkSpy  sound;
  roomRun.station(0).session()->connectAudioSink(&sound);
  start(&roomRun);
  roomRun.runFor(FIRST_MOVES);
  CHECK(pitchesIn(sound) == std::set<int>{3, 6});
}

TEST_CASE("WOPR, in the run wopr.json, goes back to the Executive with Q while it learns, as its help says" * doctest::skip(WITHOUT_PACK)) {
  CabledRoomRun roomRun(wopr());
  start(&roomRun);
  quit(&roomRun);
}

TEST_CASE("WOPR, in the run wopr.json, plays its 2048 games alone, and then leaves the board and the whole graph on the screen and waits for Q, as its help says" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  CabledRoomRun  roomRun(wopr());
  CabledStation& alto = roomRun.station(0);
  start(&roomRun);
  runUntilWOPRSays(&roomRun, "Game 2048", LEARNING_CYCLES);
  roomRun.runFor(PAUSE_CYCLES);
  const std::string learned = alto.ink(WHOLE_SCREEN);
  roomRun.runFor(PAUSE_CYCLES);
  CHECK(alto.ink(WHOLE_SCREEN) == learned);
  runUntilWOPRSays(&roomRun, TITLE, 0);
  quit(&roomRun);
}

TEST_SUITE_END();
