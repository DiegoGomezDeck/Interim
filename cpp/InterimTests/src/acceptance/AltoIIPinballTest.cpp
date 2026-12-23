#include "doctest.h"

#include "RunJSON.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/AltoPROMs.hpp"
#include "acceptance/CommittedRuns.hpp"
#include "acceptance/InterimResources.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "fakes/AudioSinkSpy.hpp"
#include "fakes/MillisClockFake.hpp"
#include "files/ROMFolderPROMs.hpp"
#include "input/AltoKey.hpp"
#include "input/InputPacer.hpp"
#include "running/ConsoleSessionHost.hpp"
#include "running/RunSession.hpp"
#include "session/InterimSession.hpp"
#include "session/SystemName.hpp"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const std::string RESTRICTED = InterimResources::folder() + "/restricted";

struct KeyChange {
  long long cycle;
  AltoKey   key;
  bool      isDown;
};

static const std::vector<KeyChange> FIRST_BALLS = {
  {100000000, AltoKey::X, true}, {101000000, AltoKey::X, false},
  {120000000, AltoKey::TAB, true}, {122000000, AltoKey::TAB, false},
  {135000000, AltoKey::S, true}, {148000000, AltoKey::S, false},
  {170000000, AltoKey::S, true}, {185000000, AltoKey::S, false}
};

static Run committedRun(const std::string& file) {
  std::ifstream     json(CommittedRuns::runFolder() + "/" + file);
  std::stringstream text;
  text << json.rdbuf();
  return RunJSON::read(file, text.str());
}

static bool lacksPack(const std::string& file) {
  return !AltoIIPROMs::present() || !std::filesystem::is_regular_file(committedRun(file).drive0In(RESTRICTED));
}

static void change(InputPacer* pacer, const KeyChange& change) {
  if (change.isDown) {
    pacer->keyDown(change.key);
    return;
  }
  pacer->keyUp(change.key);
}

static AudioSinkSpy firstBallsOf(const std::string& file, const std::string& command) {
  const double         stepMillis  = 20;
  const long long      typeCommand = 60000000;
  const long long      cycles      = 235000000;
  const Run            run         = committedRun(file);
  const ROMFolderPROMs proms       = AltoPROMs::of(SystemName::named(run.systemName()));
  bool                 typed       = false;
  size_t               nextChange  = 0;
  double               millis      = 0;
  std::ostringstream   out;
  MillisClockFake      clock;
  ConsoleSessionHost   host(&clock, out);
  AudioSinkSpy         sink;
  RunSession           running(run, &proms, RESTRICTED, &host);
  InterimSession*      session     = running.session();
  session->connectAudioSink(&sink);
  while (session->cycles() < cycles && !session->isHalted()) {
    if (!typed && session->cycles() >= typeCommand) {
      session->input()->paste(command + "\r");
      typed = true;
    }
    if (nextChange < FIRST_BALLS.size() && session->cycles() >= FIRST_BALLS[nextChange].cycle) {
      change(session->input()->pacer(), FIRST_BALLS[nextChange]);
      nextChange++;
    }
    session->step();
    millis += stepMillis;
    clock.setNowMillis(millis);
  }
  CHECK_FALSE(session->isHalted());
  return sink;
}

static double medianHertz(const AudioSinkSpy& sink) {
  const double           secondsPerCycle  = 170.068e-9;
  const int              halfWavesPerWave = 2;
  std::vector<long long> halfWaves;
  for (size_t change = 1; change < sink.cycles().size(); change++) {
    halfWaves.push_back(sink.cycles()[change] - sink.cycles()[change - 1]);
  }
  std::sort(halfWaves.begin(), halfWaves.end());
  return 1 / (halfWavesPerWave * secondsPerCycle * (double) halfWaves[halfWaves.size() / 2]);
}

TEST_CASE("Alto II XM of games.json sounds through its loudspeaker, at 469 Hz, when Pinball's ball hits a bumper" * doctest::skip(lacksPack("games.json")) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const AudioSinkSpy sink = firstBallsOf("games.json", "Pinball");
  REQUIRE(sink.cycles().size() > 100);
  CHECK(medianHertz(sink) == doctest::Approx(469).epsilon(0.02));
}

TEST_CASE("Alto II XM of allgames.json sounds through its loudspeaker, at 469 Hz, when Pinball-easy's ball hits a bumper" * doctest::skip(lacksPack("allgames.json") || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const AudioSinkSpy sink = firstBallsOf("allgames.json", "Pinball-easy");
  REQUIRE(sink.cycles().size() > 100);
  CHECK(medianHertz(sink) == doctest::Approx(469).epsilon(0.02));
}

TEST_CASE("Alto II XM of gamesb.json sounds through its loudspeaker, at 469 Hz, when Pinball-easy's ball hits a bumper" * doctest::skip(lacksPack("gamesb.json") || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const AudioSinkSpy sink = firstBallsOf("gamesb.json", "Pinball-easy");
  REQUIRE(sink.cycles().size() > 100);
  CHECK(medianHertz(sink) == doctest::Approx(469).epsilon(0.02));
}

TEST_CASE("Alto II XM of netboot-games.json sounds through its loudspeaker, at 469 Hz, when Pinball-netboot.boot's ball hits a bumper" * doctest::skip(lacksPack("netboot-games.json") || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const AudioSinkSpy sink = firstBallsOf("netboot-games.json", "BootFrom Pinball-netboot.boot");
  REQUIRE(sink.cycles().size() > 100);
  CHECK(medianHertz(sink) == doctest::Approx(469).epsilon(0.02));
}

TEST_CASE("Alto II XM of alto-boots.json sounds through its loudspeaker, at 469 Hz, when PinBall.boot's ball hits a bumper" * doctest::skip(lacksPack("alto-boots.json") || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const AudioSinkSpy sink = firstBallsOf("alto-boots.json", "BootFrom PinBall.boot");
  REQUIRE(sink.cycles().size() > 100);
  CHECK(medianHertz(sink) == doctest::Approx(469).epsilon(0.02));
}

TEST_SUITE_END();
