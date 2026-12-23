#include "doctest.h"

#include "activity/AltoHardwareActivity.hpp"
#include "audio/Loudspeaker.hpp"
#include "cpu/BusSource.hpp"
#include "cpu/EmulatorFunctions.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "disk/DiskUnit.hpp"
#include "fakes/AltoIIPROMImagesFake.hpp"
#include "fakes/AudioSinkSpy.hpp"
#include "fakes/DiskPackFake.hpp"
#include "fakes/CycleClockFake.hpp"
#include "fakes/EthernetCableSpy.hpp"
#include "fakes/EthernetTransceiverSpy.hpp"
#include "fakes/MicroWords.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "fakes/RefusingFunctionsFake.hpp"
#include "fakes/UTILOUTMicrocodeFake.hpp"
#include "input/AltoKey.hpp"
#include "input/InputPacer.hpp"
#include "input/KeysetKey.hpp"
#include "input/MouseButton.hpp"
#include "microcode/Task.hpp"
#include "room/CycledMachine.hpp"
#include "session/InterimSession.hpp"
#include "session/InterimSessionHost.hpp"
#include "session/RealTimePacer.hpp"
#include "session/Speed.hpp"
#include "snapshot/SnapshotCopy.hpp"
#include "system/AltoBoards.hpp"
#include "system/AltoIIXMSystem.hpp"

#include <string>
#include <vector>


static const double FRAME_MILLIS         = 20;
static const double DRAW_MILLIS          = 4;
static const int    CYCLES_IN_TEN_MILLIS = 58800;
static const int    FRAMES_IN_ONE_SECOND = 50;

static const unsigned short UTILOUT_9 = 0000100;

class InterimSessionHostSpy : public InterimSessionHost {
private:
  double _nowMillis;

public:
  std::vector<std::string> shown;
  std::vector<Speed>       speeds;
  std::vector<bool>        drive0Loaded;
  std::vector<int>         frameCycles;
  std::vector<int>         dacSamples;
  std::string              haltReason;
  long long                haltCycles;

  InterimSessionHostSpy() :
    _nowMillis(0),
    shown(),
    speeds(),
    drive0Loaded(),
    frameCycles(),
    dacSamples(),
    haltReason(),
    haltCycles(-1)
  {
  }

  void setNowMillis(double nowMillis) {
    _nowMillis = nowMillis;
  }

  double nowMillis() override {
    return _nowMillis;
  }

  void showFrame() override {
    shown.push_back("frame");
    _nowMillis += DRAW_MILLIS;
  }

  void showSpeed(const Speed& speed) override {
    shown.push_back("speed");
    speeds.push_back(speed);
  }

  void showActivity(const AltoHardwareActivity& activity, bool halted) override {
    shown.push_back(halted ? "activity halted" : "activity");
    drive0Loaded.push_back(activity.lights(DiskUnit::DP0).isLoaded());
    frameCycles.push_back(activity.frameCycles());
    dacSamples.push_back(activity.dacSamples());
  }

  void showHalt(const std::string& reason, long long cycles) override {
    shown.push_back("halt");
    haltReason = reason;
    haltCycles = cycles;
  }

  void pagePrinted(const PrintTray& tray) override {
  }

};

TEST_CASE("InterimSession runs no cycles in its first step, then those a real Alto runs in the host's time since the previous step") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      host;
  InterimSession             session(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  session.step();
  CHECK(session.cycles() == 0);
  host.setNowMillis(10);
  session.step();
  CHECK(session.cycles() == CYCLES_IN_TEN_MILLIS);
  CHECK(!session.isHalted());
}

TEST_CASE("InterimSession runs an Alto with the Ethernet host address it is given, which RSNF reads onto BUS[8-15] (manual 3.4, 7.1)") {
  const unsigned int         busNoneRSNFLoadL = MicroWords::bs(BusSource::NONE) | MicroWords::f1(EmulatorFunctions::RSNF) | MicroWords::LOAD_L;
  const int                  hostAddress      = 0123;
  const unsigned short       bus              = 0177523;
  const PROMImagesFake       proms            = AltoIIPROMImagesFake::repeating(busNoneRSNFLoadL);
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      host;
  InterimSession             session(&proms, &system, &controlRAM, hostAddress, AltoBoards::none(), &host);
  session.step();
  host.setNowMillis(FRAME_MILLIS);
  session.step();
  CHECK(session.machine()->processor().registers().l() == bus);
}

TEST_CASE("InterimSession plugs its Alto's Ethernet into the cable it is given, and has the cable deliver the packets waiting on it before each frame's cycles") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      host;
  EthernetCableSpy           cable;
  InterimSession             session(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  session.plugIntoCable(&cable);
  CHECK(cable.hasReceiver());
  session.step();
  host.setNowMillis(FRAME_MILLIS);
  session.step();
  CHECK(cable.receivePendingCalls() == 2);
}

TEST_CASE("InterimSession with a loudspeaker plugged into its Alto's utility port is heard through its audio sink, and lights no activity of the Digital-Analog Converter") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::holding(UTILOUTMicrocodeFake());
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      host;
  AudioSinkSpy               sink;
  InterimSession             session(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  session.connectAudioSink(&sink);
  session.plugLoudspeaker();
  UTILOUTMicrocodeFake::storeAtUTILOUT(session.machine(), UTILOUT_9);
  session.step();
  CHECK(sink.samples() == std::vector<unsigned short>({Loudspeaker::PUSHED}));
  CHECK(host.dacSamples == std::vector<int>({0}));
}

TEST_CASE("InterimSession with nothing plugged into its Alto's utility port is silent, whatever its program stores there") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::holding(UTILOUTMicrocodeFake());
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      host;
  AudioSinkSpy               sink;
  InterimSession             session(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  session.connectAudioSink(&sink);
  UTILOUTMicrocodeFake::storeAtUTILOUT(session.machine(), UTILOUT_9);
  CHECK(sink.samples().empty());
}

TEST_CASE("InterimSession runs an Alto with the Orbit board it is given, and starts with no sheet in its print tray") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      host;
  InterimSession             session(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::withOrbit(), &host);
  CHECK_FALSE(session.machine()->lacksBoardOf(Task::ORBIT));
  CHECK(session.printTray().pages() == 0);
}

TEST_CASE("InterimSession shows the host each frame it ran, then the frame's activity") {
  const PROMImagesFake           proms = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem           system;
  const OneKRAMConfiguration     controlRAM;
  InterimSessionHostSpy          host;
  InterimSession                 session(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  const std::vector<std::string> expected = { "frame", "activity", "frame", "activity" };
  session.step();
  host.setNowMillis(FRAME_MILLIS);
  session.step();
  CHECK(host.shown == expected);
}

TEST_CASE("InterimSession shows the host its speed once a second, from frame start to frame start, with the time a frame took to run and be shown") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      host;
  InterimSession             session(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  for (int frame = 0; frame <= FRAMES_IN_ONE_SECOND; frame++) {
    host.setNowMillis(frame * FRAME_MILLIS);
    session.step();
  }
  REQUIRE(host.speeds.size() == 1);
  CHECK(host.speeds[0].realTimeRatio() == doctest::Approx(1.0).epsilon(0.001));
  CHECK(host.speeds[0].millisPerFrame() == doctest::Approx(DRAW_MILLIS));
  CHECK(host.shown[host.shown.size() - 2] == "speed");
}

TEST_CASE("InterimSession elapses the host's PacedInput by the cycles it runs: a key pressed and released between two steps is released once held two fields") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      host;
  InterimSession             session(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  session.step();
  session.input()->pacer()->keyDown(AltoKey::A);
  session.input()->pacer()->keyUp(AltoKey::A);
  CHECK(session.input()->pacer()->hasWaitingChanges());
  host.setNowMillis(RealTimePacer::MAX_FRAME_MILLIS);
  session.step();
  CHECK(!session.input()->pacer()->hasWaitingChanges());
}

TEST_CASE("InterimSession runs the Alto through the PacedInput's MouseHand, so a host's mouse move between two steps is turned by the end of the next step of half a field or more") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      host;
  InterimSession             session(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  session.step();
  session.input()->mouseMoved(-40, 25);
  CHECK(session.input()->mouseHand()->isMoving());
  host.setNowMillis(RealTimePacer::MAX_FRAME_MILLIS);
  session.step();
  CHECK_FALSE(session.input()->mouseHand()->isMoving());
}

TEST_CASE("InterimSession loads a pack in a drive, so the frame's activity shows the drive loaded") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      host;
  InterimSession             session(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  DiskPackFake               pack;
  session.step();
  session.loadPack(DiskUnit::DP0, &pack);
  session.step();
  CHECK(host.drive0Loaded == std::vector<bool>({ false, true }));
}

TEST_CASE("InterimSession gives the host its screen, the Alto's frame buffer of 606 by 808 points, all black before the display controller draws") {
  const int                  points    = 606;
  const int                  scanlines = 808;
  const unsigned short       allBlack  = 0177777;
  const PROMImagesFake       proms     = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      host;
  const InterimSession       session(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  CHECK(session.screen()->width() == points);
  CHECK(session.screen()->height() == scanlines);
  CHECK(session.screen()->word(scanlines - 1, 0) == allBlack);
}

TEST_CASE("InterimSession tells the host once that the Alto halted, why and at which cycle, after the frame and its activity, and runs no more cycles") {
  const PROMImagesFake           proms = AltoIIPROMImagesFake::refusing();
  const AltoIIXMSystem           system;
  const OneKRAMConfiguration     controlRAM;
  InterimSessionHostSpy          host;
  RefusingFunctionsFake          refusing;
  InterimSession                 session(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  const std::vector<std::string> expected = { "frame", "activity", "frame", "activity halted", "halt", "frame", "activity halted" };
  session.machine()->connect(Task::EMULATOR, &refusing);
  session.step();
  host.setNowMillis(FRAME_MILLIS);
  session.step();
  host.setNowMillis(2 * FRAME_MILLIS);
  session.step();
  CHECK(session.isHalted());
  CHECK(host.haltReason == session.haltReason());
  CHECK(host.haltReason == "task 0 (emulator) mpc 0: F2 17 not emulated yet");
  CHECK(host.haltCycles == session.cycles());
  CHECK(host.shown == expected);
}

TEST_CASE("InterimSession, as a CycledMachine, runs one cycle a turn between the start of a frame it is given and its end, where it shows the frame and its activity, and elapses its PacedInput by each cycle") {
  const PROMImagesFake           proms = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem           system;
  const OneKRAMConfiguration     controlRAM;
  InterimSessionHostSpy          host;
  InterimSession                 session(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  CycledMachine*                 cycled   = &session;
  const std::vector<std::string> expected = { "frame", "activity" };
  session.input()->mouseMoved(-40, 25);
  cycled->startFrame(0);
  for (int cycle = 0; cycle < CYCLES_IN_TEN_MILLIS; cycle++) {
    cycled->cycle();
  }
  CHECK(session.cycles() == CYCLES_IN_TEN_MILLIS);
  CHECK(host.shown.empty());
  CHECK_FALSE(session.input()->mouseHand()->isMoving());
  cycled->endFrame();
  CHECK(host.shown == expected);
  CHECK_FALSE(cycled->isHalted());
}

TEST_CASE("InterimSession, as a CycledMachine, plugs its Alto's Ethernet into the transceiver of a cable, which its Ethernet controller then observes") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      host;
  const CycleClockFake       clock;
  EthernetTransceiverSpy     transceiver(&clock);
  InterimSession             session(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  CycledMachine*             cycled = &session;
  cycled->plugInto(&transceiver);
  CHECK(transceiver.hasObserver());
}

TEST_CASE("InterimSession opened from a snapshot of another starts its first frame at the cycle the snapshot was saved at: the frame's activity counts the cycles run since, not those of the Alto's life before") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      savedHost;
  InterimSessionHostSpy      restoredHost;
  InterimSession             saved(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &savedHost);
  InterimSession             restored(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &restoredHost);
  saved.machine()->run(CYCLES_IN_TEN_MILLIS);
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.cycles() == CYCLES_IN_TEN_MILLIS);
  restored.startFrame(0);
  restored.cycle();
  restored.endFrame();
  CHECK(restoredHost.frameCycles == std::vector<int>({1}));
}

TEST_CASE("InterimSession opened from a snapshot measures the speed of the cycles it runs, not of those the Alto had run before") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      savedHost;
  InterimSessionHostSpy      restoredHost;
  InterimSession             saved(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &savedHost);
  InterimSession             restored(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &restoredHost);
  saved.machine()->run(100 * CYCLES_IN_TEN_MILLIS);
  SnapshotCopy::copy(saved, &restored);
  for (int frame = 0; frame <= FRAMES_IN_ONE_SECOND; frame++) {
    restoredHost.setNowMillis(frame * FRAME_MILLIS);
    restored.step();
  }
  REQUIRE(restoredHost.speeds.size() == 1);
  CHECK(restoredHost.speeds[0].realTimeRatio() == doctest::Approx(1.0).epsilon(0.001));
}

static const int UTILIN         = 0177030;
static const int KBDAD          = 0177034;
static const int KEYBOARD_WORDS = 4;

static std::vector<unsigned short> inputWordsOf(InterimSession* session) {
  std::vector<unsigned short> words = { session->machine()->mainMemory().read(UTILIN, Task::EMULATOR, false) };
  for (int word = 0; word < KEYBOARD_WORDS; word++) {
    words.push_back(session->machine()->mainMemory().read(KBDAD + word, Task::EMULATOR, false));
  }
  return words;
}

static void run(InterimSession* session, long long cycles) {
  for (long long cycle = 0; cycle < cycles; cycle++) {
    session->cycle();
  }
}

static bool shows(const std::vector<unsigned short>& inputWords, InterimSession* session) {
  const int holds = 10;
  for (int hold = 0; hold < holds; hold++) {
    if (inputWordsOf(session) == inputWords) {
      return true;
    }
    run(session, InputPacer::HOLD_CYCLES);
  }
  return false;
}

TEST_CASE("InterimSession opened from a snapshot lets go of the key, the mouse button and the keyset key the host of the one saved held down, as its own host holds none, and the one saved goes on holding them") {
  const long long                   threeHolds = 3 * InputPacer::MOUSE_BUTTON_HOLD_CYCLES;
  const PROMImagesFake              proms      = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem              system;
  const OneKRAMConfiguration        controlRAM;
  InterimSessionHostSpy             savedHost;
  InterimSessionHostSpy             restoredHost;
  InterimSession                    saved(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &savedHost);
  InterimSession                    restored(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &restoredHost);
  const std::vector<unsigned short> idle       = inputWordsOf(&saved);
  saved.input()->pacer()->keyDown(AltoKey::A);
  saved.input()->pacer()->mouseButtonDown(MouseButton::RED);
  saved.input()->pacer()->keysetKeyDown(KeysetKey::KEY_0);
  run(&saved, threeHolds);
  const std::vector<unsigned short> held = inputWordsOf(&saved);
  SnapshotCopy::restore(saved, &restored);
  run(&saved, threeHolds);
  run(&restored, threeHolds);
  CHECK(held != idle);
  CHECK(inputWordsOf(&saved) == held);
  CHECK(inputWordsOf(&restored) == idle);
}

TEST_CASE("InterimSession opened from a snapshot types the rest of a text half pasted, which in the one saved waits for its host to let go of a key") {
  const PROMImagesFake              proms = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem              system;
  const OneKRAMConfiguration        controlRAM;
  InterimSessionHostSpy             savedHost;
  InterimSessionHostSpy             restoredHost;
  InterimSessionHostSpy             typingHost;
  InterimSession                    saved(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &savedHost);
  InterimSession                    restored(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &restoredHost);
  InterimSession                    typing(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &typingHost);
  typing.input()->paste("b");
  typing.cycle();
  const std::vector<unsigned short> typed = inputWordsOf(&typing);
  saved.input()->paste("ab");
  saved.cycle();
  saved.input()->pacer()->keyDown(AltoKey::SPACE);
  SnapshotCopy::restore(saved, &restored);
  CHECK(shows(typed, &restored));
  CHECK_FALSE(shows(typed, &saved));
}
