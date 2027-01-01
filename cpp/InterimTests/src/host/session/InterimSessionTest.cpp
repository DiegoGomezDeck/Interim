#include "doctest.h"

#include "activity/AltoHardwareActivity.hpp"
#include "audio/Loudspeaker.hpp"
#include "cpu/AddressModifier.hpp"
#include "cpu/BusSource.hpp"
#include "cpu/EmulatorFunctions.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "disk/DiskUnit.hpp"
#include "dover/PrintedPage.hpp"
#include "ethernet/EthernetFunctions.hpp"
#include "ethernet/EthernetHub.hpp"
#include "ethernet/EthernetTiming.hpp"
#include "fakes/AltoIIPROMImagesFake.hpp"
#include "fakes/AudioSinkSpy.hpp"
#include "fakes/CycleClockFake.hpp"
#include "fakes/DiskPackFake.hpp"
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
#include "room/CableLane.hpp"
#include "room/CycledMachine.hpp"
#include "session/InterimSession.hpp"
#include "session/InterimSessionHost.hpp"
#include "session/RealTimePacer.hpp"
#include "session/Speed.hpp"
#include "snapshot/Snapshot.hpp"
#include "snapshot/SnapshotCopy.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "system/Alto.hpp"
#include "system/AltoBoards.hpp"
#include "system/AltoIIXMSystem.hpp"
#include "timing/AltoTiming.hpp"

#include <memory>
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
  std::vector<bool>        trident3Loaded;
  std::vector<int>         frameCycles;
  std::vector<int>         dacSamples;
  std::string              haltReason;
  long long                haltCycles;

  InterimSessionHostSpy() :
    _nowMillis(0),
    shown(),
    speeds(),
    drive0Loaded(),
    trident3Loaded(),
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
    trident3Loaded.push_back(activity.tridentLights(3).isLoaded());
    frameCycles.push_back(activity.frameCycles());
    dacSamples.push_back(activity.dacSamples());
  }

  void showHalt(const std::string& reason, long long cycles) override {
    shown.push_back("halt");
    haltReason = reason;
    haltCycles = cycles;
  }

  void pagePrinted(const PrintTray& tray) override {
    shown.push_back("page " + std::to_string(tray.pages()));
  }

};

static const int AUDIO_DAC = 0177776;

static void writeInMemory(InterimSession* session, int address, unsigned short word) {
  const_cast<MainMemory&>(session->machine()->mainMemory()).write(address, word, Task::EMULATOR, false);
}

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

TEST_CASE("InterimSession that stood still has its cable drop the packets that came meanwhile, and delivers none of them") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      host;
  EthernetCableSpy           cable;
  InterimSession             session(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  session.plugIntoCable(&cable);
  session.missPackets();
  CHECK(cable.dropPendingCalls() == 1);
  CHECK(cable.receivePendingCalls() == 0);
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

TEST_CASE("InterimSession with an audio DAC plugged into its Alto is heard through its audio sink, whichever of the two is connected first") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      host;
  AudioSinkSpy               before;
  AudioSinkSpy               after;
  InterimSession             session(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  session.connectAudioSink(&before);
  session.plugAudioDAC();
  writeInMemory(&session, AUDIO_DAC, 0123);
  session.connectAudioSink(&after);
  writeInMemory(&session, AUDIO_DAC, 0456);
  CHECK(before.samples() == std::vector<unsigned short>({ 0123 }));
  CHECK(after.samples() == std::vector<unsigned short>({ 0456 }));
}

TEST_CASE("InterimSession with no audio DAC is silent, whatever its program stores at 177776B, and counts no samples") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      host;
  AudioSinkSpy               sink;
  InterimSession             session(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  session.connectAudioSink(&sink);
  writeInMemory(&session, AUDIO_DAC, 0123);
  session.step();
  CHECK(sink.samples().empty());
  CHECK(host.dacSamples == std::vector<int>({0}));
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

TEST_CASE("InterimSession elapses the host's PacedInput by the cycles it runs: a key pressed and released between two steps is released once held six fields, two steps of the longest frame") {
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
  CHECK(session.input()->pacer()->hasWaitingChanges());
  host.setNowMillis(2 * RealTimePacer::MAX_FRAME_MILLIS);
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

static std::vector<unsigned short> inputWordsWith(const std::vector<AltoKey>& keys) {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      host;
  InterimSession             session(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  session.holdBootKeys(keys);
  return inputWordsOf(&session);
}

TEST_CASE("InterimSession holds down the keys its Alto boots with until they are read, and again each time it is powered on") {
  const std::vector<AltoKey>        netExec = { AltoKey::BS, AltoKey::QUOTE };
  const std::vector<unsigned short> held    = inputWordsWith(netExec);
  const std::vector<unsigned short> idle    = inputWordsWith({});
  const PROMImagesFake              proms   = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem              system;
  const OneKRAMConfiguration        controlRAM;
  InterimSessionHostSpy             host;
  InterimSession                    session(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  REQUIRE(held != idle);
  session.holdBootKeys(netExec);
  session.cycle();
  CHECK(inputWordsOf(&session) == held);
  session.cycle();
  CHECK(inputWordsOf(&session) == idle);
  session.powerOff();
  CHECK(inputWordsOf(&session) == idle);
  session.powerOn();
  CHECK(inputWordsOf(&session) == held);
  session.cycle();
  CHECK(inputWordsOf(&session) == idle);
}

TEST_CASE("InterimSession opened from a snapshot of an Alto that had read the keys it booted with holds none, and holds them when it is powered off and on") {
  const std::vector<AltoKey>        netExec = { AltoKey::BS, AltoKey::QUOTE };
  const std::vector<unsigned short> held    = inputWordsWith(netExec);
  const std::vector<unsigned short> idle    = inputWordsWith({});
  const PROMImagesFake              proms   = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem              system;
  const OneKRAMConfiguration        controlRAM;
  InterimSessionHostSpy             savedHost;
  InterimSessionHostSpy             restoredHost;
  InterimSession                    saved(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &savedHost);
  InterimSession                    restored(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &restoredHost);
  saved.holdBootKeys(netExec);
  restored.holdBootKeys(netExec);
  inputWordsOf(&saved);
  saved.cycle();
  SnapshotCopy::restore(saved, &restored);
  CHECK(inputWordsOf(&restored) == idle);
  restored.powerOff();
  restored.powerOn();
  CHECK(inputWordsOf(&restored) == held);
}

TEST_CASE("InterimSession opened from a snapshot of an Alto that still waits for the Ethernet with its keys down goes on holding them") {
  const std::vector<AltoKey>        netExec = { AltoKey::BS, AltoKey::QUOTE };
  const std::vector<unsigned short> held    = inputWordsWith(netExec);
  const PROMImagesFake              proms   = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem              system;
  const OneKRAMConfiguration        controlRAM;
  InterimSessionHostSpy             savedHost;
  InterimSessionHostSpy             restoredHost;
  InterimSession                    saved(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &savedHost);
  InterimSession                    restored(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &restoredHost);
  saved.holdBootKeys(netExec);
  SnapshotCopy::restore(saved, &restored);
  restored.cycle();
  CHECK(inputWordsOf(&restored) == held);
}

static const int R5 = 5;

static unsigned short readFromMemory(InterimSession* session, int address) {
  return session->machine()->mainMemory().read(address, Task::EMULATOR, false);
}

static int executeEtherF2(InterimSession* session, SpecialFunction2 f2, unsigned short bus) {
  return session->machine()->taskSpecificFunctions(Task::ETHER)->executeF2(MicroInstruction(MicroWords::f2(f2)), bus, &session->machine()->loadableRegisters());
}

static void startTransmitting(InterimSession* session) {
  const int wordsToStart = 15;
  executeEtherF2(session, EthernetFunctions::EOSFCT, 0);
  for (int word = 0; word < wordsToStart; word++) {
    executeEtherF2(session, EthernetFunctions::EODFCT, 0123);
  }
}

static void startReceiving(InterimSession* session) {
  executeEtherF2(session, EthernetFunctions::EISFCT, 0);
}

static bool hasReceived(InterimSession* session) {
  return executeEtherF2(session, EthernetFunctions::ECBFCT, 0) != AddressModifier::NONE;
}

TEST_CASE("InterimSession powered off runs no cycle and shows its host nothing, and its screen is black") {
  const unsigned short       allBlack = 0177777;
  const PROMImagesFake       proms    = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      host;
  InterimSession             session(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  const AltoScreen*          screen = session.screen();
  CHECK_FALSE(session.isOff());
  session.step();
  host.setNowMillis(FRAME_MILLIS);
  session.step();
  host.shown.clear();
  session.powerOff();
  host.setNowMillis(2 * FRAME_MILLIS);
  session.step();
  CHECK(session.isOff());
  CHECK(session.isHalted());
  CHECK(session.cycles() == 0);
  CHECK(host.shown.empty());
  CHECK(session.screen() == screen);
  CHECK(screen->word(0, 0) == allBlack);
}

TEST_CASE("InterimSession powered on again starts cold: at cycle 0, with neither the memory nor the registers of before, on the host address its backplane has") {
  const int                  address     = 01000;
  const int                  hostAddress = 0123;
  const PROMImagesFake       proms       = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      host;
  InterimSessionHostSpy      coldHost;
  InterimSession             session(&proms, &system, &controlRAM, hostAddress, AltoBoards::none(), &host);
  const InterimSession       cold(&proms, &system, &controlRAM, hostAddress, AltoBoards::none(), &coldHost);
  session.machine()->run(CYCLES_IN_TEN_MILLIS);
  session.machine()->loadableRegisters().loadR(R5, 0123);
  writeInMemory(&session, address, 0123);
  REQUIRE(readFromMemory(&session, address) == 0123);
  session.powerOff();
  session.powerOn();
  CHECK_FALSE(session.isOff());
  CHECK_FALSE(session.isHalted());
  CHECK(readFromMemory(&session, address) == 0);
  CHECK(SnapshotCopy::savesTheSame(session, cold));
}

TEST_CASE("InterimSession powered on again has the same packs in its drives, with what was written on them") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      host;
  InterimSession             session(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::withTrident(), &host);
  DiskPackFake               diablo;
  DiskPackFake               trident(815);
  session.loadPack(DiskUnit::DP0, &diablo);
  session.loadTridentPack(3, &trident);
  diablo.write(0, 1, 11, DiskRecord::DATA, 255, 0x9ABC);
  session.powerOff();
  session.powerOn();
  session.startFrame(0);
  session.endFrame();
  CHECK(host.drive0Loaded == std::vector<bool>({ true }));
  CHECK(host.trident3Loaded == std::vector<bool>({ true }));
  CHECK(diablo.read(0, 1, 11, DiskRecord::DATA, 255) == 0x9ABC);
}

TEST_CASE("InterimSession powered on again runs an Alto that had halted") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::refusing();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      host;
  RefusingFunctionsFake      refusing;
  InterimSession             session(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  session.machine()->connect(Task::EMULATOR, &refusing);
  session.cycle();
  REQUIRE(session.isHalted());
  session.powerOff();
  session.powerOn();
  CHECK_FALSE(session.isHalted());
  CHECK(session.haltReason().empty());
}

TEST_CASE("InterimSession powered on again holds no key held before, and types nothing that was left to type or typed while it was off") {
  const long long                   threeHolds = 3 * InputPacer::MOUSE_BUTTON_HOLD_CYCLES;
  const PROMImagesFake              proms      = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem              system;
  const OneKRAMConfiguration        controlRAM;
  InterimSessionHostSpy             host;
  InterimSession                    session(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  const std::vector<unsigned short> idle = inputWordsOf(&session);
  session.input()->pacer()->keyDown(AltoKey::A);
  session.input()->paste("before");
  run(&session, threeHolds);
  REQUIRE(inputWordsOf(&session) != idle);
  session.powerOff();
  session.input()->pacer()->keyDown(AltoKey::B);
  session.input()->paste("while off");
  session.powerOn();
  for (int hold = 0; hold < 10; hold++) {
    CHECK(inputWordsOf(&session) == idle);
    run(&session, InputPacer::HOLD_CYCLES);
  }
}

TEST_CASE("InterimSession powered on again sounds on the speaker its host connected") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      host;
  AudioSinkSpy               speaker;
  InterimSession             session(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  session.connectAudioSink(&speaker);
  session.plugAudioDAC();
  session.powerOff();
  session.powerOn();
  writeInMemory(&session, AUDIO_DAC, 0123);
  CHECK(speaker.samples() == std::vector<unsigned short>({ 0123 }));
}

TEST_CASE("InterimSession powered on again has the loudspeaker still plugged into its Alto's utility port, at rest, silent while the Alto was off") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::holding(UTILOUTMicrocodeFake());
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      host;
  AudioSinkSpy               sink;
  InterimSession             session(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  session.connectAudioSink(&sink);
  session.plugLoudspeaker();
  UTILOUTMicrocodeFake::storeAtUTILOUT(session.machine(), UTILOUT_9);
  session.powerOff();
  session.step();
  CHECK(sink.samples() == std::vector<unsigned short>({Loudspeaker::PUSHED}));
  session.powerOn();
  UTILOUTMicrocodeFake::storeAtUTILOUT(session.machine(), UTILOUT_9);
  CHECK(sink.samples() == std::vector<unsigned short>({Loudspeaker::PUSHED, Loudspeaker::PUSHED}));
}

TEST_CASE("InterimSession powered off and on again keeps the sheets printed before in its print tray") {
  const PROMImagesFake               proms = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem               system;
  const OneKRAMConfiguration         controlRAM;
  InterimSessionHostSpy              host;
  InterimSession                     session(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::withOrbit(), &host);
  const PrintTray* const             tray  = &session.printTray();
  const std::unique_ptr<PrintedPage> sheet(new PrintedPage());
  const_cast<PrintTray*>(tray)->pagePrinted(*sheet);
  session.powerOff();
  session.powerOn();
  CHECK(&session.printTray() == tray);
  CHECK(tray->pages() == 1);
}

TEST_CASE("InterimSession powered on again is on the cable of its host, whose packets sent to it while it was off are lost") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      host;
  EthernetCableSpy           cable;
  InterimSession             session(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  session.plugIntoCable(&cable);
  session.powerOff();
  PacketReceiver* const whileOff = cable.receiver();
  session.powerOn();
  CHECK(cable.receivePendingCalls() == 1);
  CHECK(cable.receiver() != whileOff);
}

TEST_CASE("InterimSession powered off cuts the packet it was sending: the cable falls silent and the others on it go on, and once powered on again it hears them") {
  const unsigned int         neverTouchesTheEthernet = 0;
  const double               threeWordsMillis        = 0.02;
  const PROMImagesFake       proms                   = AltoIIPROMImagesFake::repeating(neverTouchesTheEthernet);
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      firstHost;
  InterimSessionHostSpy      secondHost;
  InterimSessionHostSpy      clock;
  InterimSession             first(&proms, &system, &controlRAM, 0101, AltoBoards::none(), &firstHost);
  InterimSession             second(&proms, &system, &controlRAM, 0102, AltoBoards::none(), &secondHost);
  CableLane                  lane({ &first, &second }, &clock);
  lane.step();
  startTransmitting(&first);
  clock.setNowMillis(threeWordsMillis);
  lane.step();
  const long long cut = lane.cycles();
  first.powerOff();
  lane.awaitSilence();
  CHECK(lane.cycles() > cut);
  CHECK(lane.cycles() < cut + EthernetHub::PROPAGATION_CYCLES + EthernetTiming::WORD_CYCLES);
  CHECK(first.cycles() == 0);
  CHECK(second.cycles() == lane.cycles());
  first.powerOn();
  startReceiving(&first);
  startTransmitting(&second);
  lane.awaitSilence();
  CHECK(hasReceived(&first));
}

static void checkRunsWithTheLane(long long cycles, long long laneCycles) {
  CHECK(cycles >= laneCycles);
  CHECK(cycles <= (double) laneCycles * 1.0001);
}

TEST_CASE("InterimSession powered on again on a cable runs the cycles of its lane from then on, at the pace of its crystal, and no more for the time it was off") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      firstHost;
  InterimSessionHostSpy      secondHost;
  InterimSessionHostSpy      clock;
  InterimSession             first(&proms, &system, &controlRAM, 0101, AltoBoards::none(), &firstHost);
  InterimSession             second(&proms, &system, &controlRAM, 0102, AltoBoards::none(), &secondHost);
  CableLane                  lane({ &first, &second }, &clock);
  lane.step();
  first.powerOff();
  clock.setNowMillis(FRAME_MILLIS);
  lane.step();
  const long long laneCycles = lane.cycles();
  checkRunsWithTheLane(second.cycles(), laneCycles);
  first.powerOn();
  clock.setNowMillis(2 * FRAME_MILLIS);
  lane.step();
  CHECK(first.cycles() == lane.cycles() - laneCycles);
  checkRunsWithTheLane(second.cycles(), lane.cycles());
}

TEST_CASE("InterimSession powered on on a cable whose Altos were all off runs at once, and catches up no more than a paused frame") {
  const double               tenMinutes  = 600000;
  const long long            fiftyMillis = 50 * (long long) AltoTiming::CYCLES_PER_SECOND / 1000;
  const PROMImagesFake       proms       = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      host;
  InterimSessionHostSpy      clock;
  InterimSession             session(&proms, &system, &controlRAM, 0101, AltoBoards::none(), &host);
  CableLane                  lane({ &session }, &clock);
  lane.step();
  session.powerOff();
  CHECK(lane.isHalted());
  clock.setNowMillis(tenMinutes);
  session.powerOn();
  CHECK_FALSE(lane.isHalted());
  lane.step();
  CHECK(session.cycles() > 0);
  CHECK(session.cycles() <= fiftyMillis + 1);
}

TEST_CASE("InterimSession powered on again off a cable runs no cycles for the time it was off, and measures its speed from then on") {
  const double               tenMinutes = 600000;
  const PROMImagesFake       proms      = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      host;
  InterimSession             session(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  session.step();
  host.setNowMillis(FRAME_MILLIS);
  session.step();
  session.powerOff();
  host.setNowMillis(tenMinutes);
  session.powerOn();
  session.step();
  CHECK(session.cycles() == 0);
  for (int frame = 1; frame <= FRAMES_IN_ONE_SECOND; frame++) {
    host.setNowMillis(tenMinutes + frame * FRAME_MILLIS);
    session.step();
  }
  REQUIRE(host.speeds.size() == 1);
  CHECK(host.speeds[0].realTimeRatio() == doctest::Approx(1.0).epsilon(0.001));
}

static bool savedOff(const InterimSession& session) {
  const auto     snapshot = std::make_unique<Snapshot>();
  SnapshotWriter writer(snapshot.get());
  session.saveTo(&writer);
  SnapshotReader reader(snapshot.get());
  return reader.readBool("off", false);
}

TEST_CASE("InterimSession saves in a snapshot, by the name off, whether its Alto was off, and one opened from it is as it was") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      savedHost;
  InterimSessionHostSpy      openedHost;
  InterimSession             saved(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &savedHost);
  InterimSession             opened(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &openedHost);
  CHECK_FALSE(savedOff(saved));
  saved.powerOff();
  CHECK(savedOff(saved));
  SnapshotCopy::copy(saved, &opened);
  CHECK(opened.isOff());
  saved.powerOn();
  SnapshotCopy::copy(saved, &opened);
  CHECK_FALSE(opened.isOff());
}

TEST_CASE("InterimSession opened from a snapshot that does not say whether its Alto was off, as those saved before Altos had a power button, is on") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      host;
  Alto                       before(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none());
  InterimSession             opened(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  const auto                 snapshot = std::make_unique<Snapshot>();
  SnapshotWriter             writer(snapshot.get());
  before.run(CYCLES_IN_TEN_MILLIS);
  before.saveTo(&writer);
  SnapshotReader reader(snapshot.get());
  opened.powerOff();
  opened.restoreFrom(&reader);
  CHECK_FALSE(opened.isOff());
  CHECK(opened.cycles() == CYCLES_IN_TEN_MILLIS);
}

static const unsigned short FEED_300  = 0100454;
static const unsigned short FEED_1000 = 0101750;

TEST_CASE("InterimSession keeps the paper of the HyType printer plugged into its Alto where it was when the Alto is powered off and on: the printer has a power supply of its own (manual 5.4.1)") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::holding(UTILOUTMicrocodeFake());
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      host;
  InterimSession             session(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  session.plugHyTypePrinter();
  UTILOUTMicrocodeFake::storeAtUTILOUT(session.machine(), FEED_300);
  CHECK(session.printTray().pages() == 0);
  session.powerOff();
  session.powerOn();
  UTILOUTMicrocodeFake::storeAtUTILOUT(session.machine(), FEED_300);
  session.deliverPrintedPages();
  CHECK(session.printTray().pages() == 1);
}

TEST_CASE("InterimSession tells its host of a page that its Alto printed in a frame at the end of the frame, as the Alto may run on a thread that cannot touch the host's page") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::holding(UTILOUTMicrocodeFake());
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      host;
  InterimSession             session(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  session.plugHyTypePrinter();
  session.startFrame(0);
  UTILOUTMicrocodeFake::storeAtUTILOUT(session.machine(), FEED_1000);
  CHECK(host.shown.empty());
  session.endFrame();
  REQUIRE_FALSE(host.shown.empty());
  CHECK(host.shown[0] == "page 1");
  CHECK(session.printTray().pages() == 1);
}

TEST_CASE("InterimSession opened from a snapshot has the paper of its HyType printer where it was") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::holding(UTILOUTMicrocodeFake());
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      host;
  InterimSession             saved(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  InterimSession             opened(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  saved.plugHyTypePrinter();
  opened.plugHyTypePrinter();
  UTILOUTMicrocodeFake::storeAtUTILOUT(saved.machine(), FEED_300);
  SnapshotCopy::copy(saved, &opened);
  opened.powerOff();
  opened.powerOn();
  UTILOUTMicrocodeFake::storeAtUTILOUT(opened.machine(), FEED_300);
  opened.deliverPrintedPages();
  CHECK(opened.printTray().pages() == 1);
}

TEST_CASE("InterimSession opened from a snapshot saved without a HyType printer has the paper of its own as it was") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::holding(UTILOUTMicrocodeFake());
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      host;
  InterimSession             saved(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  InterimSession             opened(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  const auto                 snapshot = std::make_unique<Snapshot>();
  SnapshotWriter             writer(snapshot.get());
  saved.saveTo(&writer);
  SnapshotReader reader(snapshot.get());
  opened.plugHyTypePrinter();
  opened.restoreFrom(&reader);
  UTILOUTMicrocodeFake::storeAtUTILOUT(opened.machine(), FEED_300);
  opened.deliverPrintedPages();
  CHECK(opened.printTray().pages() == 0);
}

TEST_CASE("InterimSession tells what its Alto sent and heard on the cable in a frame, and starts the next one with nothing; off a cable, it tells nothing") {
  const PROMImagesFake       proms = AltoIIPROMImagesFake::running();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  InterimSessionHostSpy      host;
  const CycleClockFake       clock;
  EthernetTransceiverSpy     cable(&clock);
  InterimSession             session(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none(), &host);
  CHECK_FALSE(session.cableActivity().hasCollided());
  static_cast<CycledMachine*>(&session)->plugInto(&cable);
  cable.detectCollision();
  CHECK(session.cableActivity().hasCollided());
  session.step();
  CHECK_FALSE(session.cableActivity().hasCollided());
}
