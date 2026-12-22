#include "doctest.h"

#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/AltoIPROMs.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "audio/AudioSink.hpp"
#include "audio/LockedAudioSink.hpp"
#include "audio/ResamplingAudioSink.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "cpu/PROMImages.hpp"
#include "disk/DiskUnit.hpp"
#include "fakes/AudioSinkSpy.hpp"
#include "fakes/OrbitBoard.hpp"
#include "fakes/TridentBoard.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"
#include "input/AltoKey.hpp"
#include "session/InterimSession.hpp"
#include "session/InterimSessionHost.hpp"
#include "system/AltoISystem.hpp"

#include <algorithm>
#include <filesystem>
#include <functional>
#include <string>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const bool WITHOUT_MUSIC = !AltoIPROMs::present() || !AltoIIDisks::present("music.dsk");

class AltoIMusicPROMs : public PROMImages {
private:
  static constexpr const char* DISPATCH_PROM = "ACSOURCE.NEW";

  const PROMImageFiles _altoI;
  const PROMImageFiles _dispatch;

  const PROMImageFiles& filesOf(const std::string& prom) const {
    return prom == DISPATCH_PROM ? _dispatch : _altoI;
  }

public:
  AltoIMusicPROMs() :
    _altoI(AltoIPROMs::folder()),
    _dispatch(std::filesystem::path(AltoIIPROMs::folder()).parent_path().string())
  {
  }

  int size(const std::string& prom) const override {
    return filesOf(prom).size(prom);
  }

  unsigned int read(const std::string& prom, int address) const override {
    return filesOf(prom).read(prom, address);
  }

};

class MusicSessionHost : public InterimSessionHost {
private:
  double _nowMillis;

public:
  MusicSessionHost() :
    _nowMillis(0)
  {
  }

  void elapse(double millis) {
    _nowMillis += millis;
  }

  double nowMillis() override {
    return _nowMillis;
  }

  void showFrame() override {
  }

  void showSpeed(const Speed& speed) override {
  }

  void showActivity(const AltoHardwareActivity& activity, bool halted) override {
  }

  void showHalt(const std::string& reason, long long cycles) override {
  }

  void pagePrinted(const PrintTray& tray) override {
  }

};

class AudioSinkFanOut : public AudioSink {
private:
  const std::vector<AudioSink*> _sinks;

public:
  explicit AudioSinkFanOut(const std::vector<AudioSink*>& sinks) :
    _sinks(sinks)
  {
  }

  void writeSample(long long cycle, unsigned short sample) override {
    for (AudioSink* sink : _sinks) {
      sink->writeSample(cycle, sample);
    }
  }

};

struct TypedText {
  long long   cycle;
  std::string text;
};

TEST_CASE("Alto I session plays the Smalltalk-72 Music System from music.dsk through the sink it connects, as both hosts connect theirs: the commands of music.json typed from 30000000 on and LF from 424000000, every 20 ms step of the host renders 960 frames at 48 kHz, in blocks of 512 for the iOS host's LockedAudioSink and one by one for the web host's ResamplingAudioSink, and both play the same levels, which change more than 1000 times; the samples reach the sink only after LF goes down, each stamped later than the one before, and keep coming in the last 1000000 microcycles of the 480000000" * doctest::skip(WITHOUT_MUSIC) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const int                    deviceRate      = 48000;
  const double                 stepMillis      = 20;
  const int                    stepFrames      = 960;
  const int                    blockFrames     = 512;
  const long long              cycles          = 480000000;
  const long long              lfDown          = 424000000;
  const long long              lfUp            = 425000000;
  const long long              lastMillion     = 1000000;
  const std::vector<TypedText> typed           = {{30000000, "12/18 1200\n"}, {60000000, "@hh\n"}, {200000000, "resume hh.sv2\n"}, {420000000, "hh p"}};
  const AltoIMusicPROMs        proms;
  const AltoISystem            altoI;
  const OneKRAMConfiguration   controlRAM;
  DiskPackFile                 pack(AltoIIDisks::path("music.dsk"));
  MusicSessionHost             host;
  InterimSession               session(&proms, &altoI, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE, OrbitBoard::NONE, &host);
  ResamplingAudioSink          web(deviceRate);
  ResamplingAudioSink          iOS(deviceRate);
  LockedAudioSink              locked(&iOS);
  AudioSinkSpy                 spy;
  AudioSinkFanOut              hosts({&web, &locked, &spy});
  std::vector<float>           iOSLevels((size_t) stepFrames);
  bool                         same            = true;
  int                          levelChanges    = 0;
  float                        previousLevel   = 0;
  size_t                       nextTyped       = 0;
  session.loadPack(DiskUnit::DP0, &pack);
  session.connectAudioSink(&hosts);
  session.step();
  while (session.cycles() < cycles && !session.isHalted()) {
    if (nextTyped < typed.size() && session.cycles() >= typed[nextTyped].cycle) {
      session.input()->paste(typed[nextTyped].text);
      nextTyped++;
    }
    if (session.cycles() >= lfDown && session.cycles() < lfUp) {
      session.input()->pacer()->keyDown(AltoKey::LF);
    }
    if (session.cycles() >= lfUp) {
      session.input()->pacer()->keyUp(AltoKey::LF);
    }
    host.elapse(stepMillis);
    session.step();
    for (int first = 0; first < stepFrames; first += blockFrames) {
      locked.render(iOSLevels.data() + first, std::min(blockFrames, stepFrames - first));
    }
    for (int frame = 0; frame < stepFrames; frame++) {
      const float level = web.nextLevel();
      same          = same && level == iOSLevels[(size_t) frame];
      levelChanges += level != previousLevel ? 1 : 0;
      previousLevel = level;
    }
  }
  CHECK_FALSE(session.isHalted());
  CHECK(same);
  CHECK(levelChanges > 1000);
  REQUIRE_FALSE(spy.cycles().empty());
  CHECK(spy.cycles().front() > lfDown);
  CHECK(std::adjacent_find(spy.cycles().begin(), spy.cycles().end(), std::greater_equal<long long>()) == spy.cycles().end());
  CHECK(spy.cycles().back() > cycles - lastMillion);
}

TEST_SUITE_END();
