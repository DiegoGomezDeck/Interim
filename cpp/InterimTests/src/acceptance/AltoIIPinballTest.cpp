#include "doctest.h"

#include "RunJSON.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/AltoPROMs.hpp"
#include "acceptance/InterimResources.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "demos/CommittedRuns.hpp"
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
#include <functional>
#include <sstream>
#include <string>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const std::string RESTRICTED = InterimResources::folder() + "/restricted";

struct KeyChange {
  long long cyclesAfterTheCommand;
  AltoKey   key;
  bool      isDown;
};

static const std::vector<KeyChange> FIRST_BALLS = {
  {32000000, AltoKey::X, true}, {33000000, AltoKey::X, false},
  {52000000, AltoKey::TAB, true}, {54000000, AltoKey::TAB, false},
  {67000000, AltoKey::S, true}, {80000000, AltoKey::S, false},
  {102000000, AltoKey::S, true}, {117000000, AltoKey::S, false}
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
  const long long      cycles      = 167000000;
  const Run            run         = committedRun(file);
  const ROMFolderPROMs proms       = AltoPROMs::of(SystemName::named(run.systemName()));
  double               millis      = 0;
  std::ostringstream   out;
  MillisClockFake      clock;
  ConsoleSessionHost   host(&clock, out);
  AudioSinkSpy         sink;
  RunSession           running(run, &proms, RESTRICTED, &host);
  InterimSession*      session     = running.session();
  session->connectAudioSink(&sink);
  const auto stepUntil = [&](const std::function<bool()>& isTime) {
    while (!isTime() && !session->isHalted()) {
      session->step();
      millis += stepMillis;
      clock.setNowMillis(millis);
    }
  };
  stepUntil([&] { return session->cycles() >= typeCommand; });
  session->input()->paste(command + "\r");
  stepUntil([&] { return session->input()->isAtRest(); });
  const long long commandTyped = session->cycles();
  for (const KeyChange& next : FIRST_BALLS) {
    stepUntil([&] { return session->cycles() >= commandTyped + next.cyclesAfterTheCommand; });
    change(session->input()->pacer(), next);
  }
  stepUntil([&] { return session->cycles() >= commandTyped + cycles; });
  CHECK_FALSE(session->isHalted());
  return sink;
}

static double hertzOf(long long halfWaveCycles) {
  const double secondsPerCycle  = 170.068e-9;
  const int    halfWavesPerWave = 2;
  return 1 / (halfWavesPerWave * secondsPerCycle * (double) halfWaveCycles);
}

static double commonestHertz(const AudioSinkSpy& sink) {
  std::vector<double> hertz;
  for (size_t change = 1; change < sink.cycles().size(); change++) {
    hertz.push_back(hertzOf(sink.cycles()[change] - sink.cycles()[change - 1]));
  }
  const auto waves = [&](double pitch) {
    return std::count_if(hertz.begin(), hertz.end(), [&](double wave) { return wave == doctest::Approx(pitch).epsilon(0.02); });
  };
  return *std::max_element(hertz.begin(), hertz.end(), [&](double left, double right) { return waves(left) < waves(right); });
}

TEST_CASE("Alto II XM of games.json sounds through its loudspeaker, most often at 469 Hz, when Pinball's ball hits a bumper" * doctest::skip(lacksPack("games.json")) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const AudioSinkSpy sink = firstBallsOf("games.json", "Pinball");
  REQUIRE(sink.cycles().size() > 100);
  CHECK(commonestHertz(sink) == doctest::Approx(469).epsilon(0.02));
}

TEST_CASE("Alto II XM of pinball.json sounds through its loudspeaker, most often at 469 Hz, when Pinball-easy's ball hits a bumper" * doctest::skip(lacksPack("pinball.json") || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const AudioSinkSpy sink = firstBallsOf("pinball.json", "Pinball-easy");
  REQUIRE(sink.cycles().size() > 100);
  CHECK(commonestHertz(sink) == doctest::Approx(469).epsilon(0.02));
}

TEST_CASE("Alto II XM of gamesb.json sounds through its loudspeaker, most often at 469 Hz, when Pinball-easy's ball hits a bumper" * doctest::skip(lacksPack("gamesb.json") || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const AudioSinkSpy sink = firstBallsOf("gamesb.json", "Pinball-easy");
  REQUIRE(sink.cycles().size() > 100);
  CHECK(commonestHertz(sink) == doctest::Approx(469).epsilon(0.02));
}

TEST_CASE("Alto II XM of netboot-games.json sounds through its loudspeaker, most often at 469 Hz, when Pinball-netboot.boot's ball hits a bumper" * doctest::skip(lacksPack("netboot-games.json") || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const AudioSinkSpy sink = firstBallsOf("netboot-games.json", "BootFrom Pinball-netboot.boot");
  REQUIRE(sink.cycles().size() > 100);
  CHECK(commonestHertz(sink) == doctest::Approx(469).epsilon(0.02));
}

TEST_CASE("Alto II XM of alto-boots.json sounds through its loudspeaker, most often at 469 Hz, when PinBall.boot's ball hits a bumper" * doctest::skip(lacksPack("alto-boots.json") || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const AudioSinkSpy sink = firstBallsOf("alto-boots.json", "BootFrom PinBall.boot");
  REQUIRE(sink.cycles().size() > 100);
  CHECK(commonestHertz(sink) == doctest::Approx(469).epsilon(0.02));
}

TEST_SUITE_END();
