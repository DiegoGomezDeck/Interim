#include "doctest.h"

#include "Run.hpp"
#include "RunJSON.hpp"
#include "activity/AltoHardwareActivity.hpp"
#include "audio/Loudspeaker.hpp"
#include "disk/DiskUnit.hpp"
#include "fakes/AltoIIPROMImagesFake.hpp"
#include "fakes/AudioSinkSpy.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "fakes/PackOpenerSpy.hpp"
#include "fakes/QuietSessionHost.hpp"
#include "fakes/UTILOUTMicrocodeFake.hpp"
#include "memory/MainMemory.hpp"
#include "microcode/Task.hpp"
#include "session/InterimSession.hpp"
#include "session/RunAssembly.hpp"
#include "system/AltoBoards.hpp"

#include <stdexcept>
#include <string>
#include <vector>


static const int            AUDIO_DAC = 0177776;
static const int            KBDAD     = 0177034;
static const unsigned short UTILOUT_9 = 0000100;
static const unsigned short FEED_1023 = 0101777;
static const unsigned short NO_KEYS   = 0177777;
static const unsigned short WITH_BS   = 0177776;

static Run runOf(const std::string& json) {
  return RunJSON::read("run.json", json);
}

class LoadedDrivesSpy : public QuietSessionHost {
public:
  std::vector<std::string> loaded;

  LoadedDrivesSpy() :
    loaded()
  {
  }

  void showActivity(const AltoHardwareActivity& activity, bool halted) override {
    note(activity.lights(DiskUnit::DP0).isLoaded(), "DP0");
    note(activity.lights(DiskUnit::DP1).isLoaded(), "DP1");
    for (int drive = 0; drive < AltoHardwareActivity::TRIDENT_DRIVES; drive++) {
      note(activity.tridentLights(drive).isLoaded(), "Trident " + std::to_string(drive));
    }
  }

private:
  void note(bool isLoaded, const std::string& drive) {
    if (isLoaded) {
      loaded.push_back(drive);
    }
  }

};

class RunAssemblyRig {
private:
  const PROMImagesFake _proms;
  LoadedDrivesSpy      _host;
  const Run            _run;

public:
  InterimSession session;
  AudioSinkSpy   sink;

  explicit RunAssemblyRig(const std::string& json) :
    _proms(AltoIIPROMImagesFake::holding(UTILOUTMicrocodeFake())),
    _host(),
    _run(runOf(json)),
    session(RunAssembly::sessionOf(_run, &_proms, &_host)),
    sink()
  {
    RunAssembly::plugDevicesOf(_run, &session);
    RunAssembly::holdBootKeysOf(_run, &session);
    session.connectAudioSink(&sink);
  }

  void loadPacks(PackOpener* packs) {
    RunAssembly::loadPacksOf(_run, "restricted", packs, &session);
  }

  std::vector<std::string> loadedDrives() {
    session.step();
    return _host.loaded;
  }

  void startFromScratch() {
    RunAssembly::startFromScratch(_run, &session);
  }

};

TEST_CASE("RunAssembly gives the Alto of a run the boards that its drives and printer need") {
  CHECK_FALSE(RunAssembly::boardsOf(runOf("{\"drive0\": null}")).hasTrident());
  CHECK_FALSE(RunAssembly::boardsOf(runOf("{\"drive0\": null}")).hasOrbit());
  CHECK(RunAssembly::boardsOf(runOf("{\"drive0\": null, \"trident0\": \"blank T-80\"}")).hasTrident());
  CHECK(RunAssembly::boardsOf(runOf("{\"drive0\": null, \"printer\": \"dover\"}")).hasOrbit());
}

TEST_CASE("RunAssembly opens the session of a run with its boards in the Alto") {
  RunAssemblyRig plain("{\"drive0\": null}");
  RunAssemblyRig full("{\"drive0\": null, \"trident0\": \"blank T-80\", \"printer\": \"dover\"}");
  CHECK(plain.session.machine()->lacksBoardOf(Task::TRIDENT_OUTPUT));
  CHECK(plain.session.machine()->lacksBoardOf(Task::ORBIT));
  CHECK_FALSE(full.session.machine()->lacksBoardOf(Task::TRIDENT_OUTPUT));
  CHECK_FALSE(full.session.machine()->lacksBoardOf(Task::ORBIT));
}

TEST_CASE("RunAssembly plugs a loudspeaker or a HyType printer into the utility port of the Alto of a run that says so") {
  RunAssemblyRig pinball("{\"drive0\": null, \"utilityPort\": \"loudspeaker\"}");
  UTILOUTMicrocodeFake::storeAtUTILOUT(pinball.session.machine(), UTILOUT_9);
  CHECK(pinball.sink.samples() == std::vector<unsigned short>({ Loudspeaker::PUSHED }));

  RunAssemblyRig gypsy("{\"drive0\": null, \"utilityPort\": \"hytype\"}");
  UTILOUTMicrocodeFake::storeAtUTILOUT(gypsy.session.machine(), FEED_1023);
  gypsy.session.deliverPrintedPages();
  CHECK(gypsy.session.printTray().pages() == 2);
}

TEST_CASE("RunAssembly plugs an audio DAC only into the Alto of a run that plays through it") {
  RunAssemblyRig music("{\"drive0\": null, \"playsAudioDAC\": true}");
  RunAssemblyRig silent("{\"drive0\": null}");
  const_cast<MainMemory&>(music.session.machine()->mainMemory()).write(AUDIO_DAC, 0123, Task::EMULATOR, false);
  const_cast<MainMemory&>(silent.session.machine()->mainMemory()).write(AUDIO_DAC, 0123, Task::EMULATOR, false);
  CHECK(music.sink.samples() == std::vector<unsigned short>({ 0123 }));
  CHECK(silent.sink.samples().empty());
}

static unsigned short firstKeyboardWordOf(InterimSession* session) {
  return session->machine()->mainMemory().read(KBDAD, Task::EMULATOR, false);
}

TEST_CASE("RunAssembly holds down the boot keys of a run that starts by itself, and those of one that waits for its power button once it is powered on") {
  RunAssemblyRig ready("{\"drive0\": null, \"bootKeys\": [\"BS\"]}");
  RunAssemblyRig waiting("{\"drive0\": null, \"bootKeys\": [\"BS\"], \"power\": \"button\"}");
  RunAssemblyRig plain("{\"drive0\": null}");
  ready.startFromScratch();
  waiting.startFromScratch();
  plain.startFromScratch();
  CHECK(firstKeyboardWordOf(&ready.session)   == WITH_BS);
  CHECK(firstKeyboardWordOf(&waiting.session) == NO_KEYS);
  CHECK(firstKeyboardWordOf(&plain.session)   == NO_KEYS);
  waiting.session.powerOn();
  CHECK(firstKeyboardWordOf(&waiting.session) == WITH_BS);
}

TEST_CASE("RunAssembly starts a run from scratch with its Alto off when it waits for its power button, on otherwise") {
  RunAssemblyRig waiting("{\"drive0\": null, \"power\": \"button\"}");
  RunAssemblyRig ready("{\"drive0\": null}");
  waiting.startFromScratch();
  ready.startFromScratch();
  CHECK(waiting.session.isOff());
  CHECK_FALSE(ready.session.isOff());
}

TEST_CASE("RunAssembly loads the packs that a run names, each into its drive, opened by the host") {
  RunAssemblyRig rig("{\"drive0\": \"a.dsk\", \"drive1\": \"b.dsk\", \"trident0\": \"c.dsk300\", \"trident2\": \"blank T-80\"}");
  PackOpenerSpy  packs;
  rig.loadPacks(&packs);
  CHECK(packs.opened == std::vector<std::string>({ "Diablo restricted/a.dsk", "Diablo restricted/b.dsk", "Trident restricted/c.dsk300 of 19 heads", "blank Trident of 5 heads" }));
  CHECK(rig.loadedDrives() == std::vector<std::string>({ "DP0", "DP1", "Trident 0", "Trident 2" }));
}

TEST_CASE("RunAssembly opens no pack for a run whose drives are empty") {
  RunAssemblyRig rig("{\"drive0\": null}");
  PackOpenerSpy  packs;
  rig.loadPacks(&packs);
  CHECK(packs.opened.empty());
  CHECK(rig.loadedDrives().empty());
}
