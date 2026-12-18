#include "doctest.h"

#include "AltoAlanSession.hpp"
#include "AltoAlanSessionHost.hpp"
#include "AltoIIActivity.hpp"
#include "AltoIIXMSystem.hpp"
#include "RealTimePacer.hpp"
#include "Speed.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "disk/DiskUnit.hpp"
#include "fakes/DiskPackFake.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "input/AltoKey.hpp"
#include "input/InputPacer.hpp"

#include <string>
#include <vector>


static const char* const  MICROCODE_PROMS[]    = { "U55", "U64", "U65", "U63", "U53", "U60", "U61", "U62" };
static const char* const  CONSTANT_PROMS[]     = { "C0", "C1", "C2", "C3" };
static const char* const  DISPATCH_PROM        = "ACSOURCE.NEW";
static const int          MICROCODE_WORDS      = 1024;
static const int          CONSTANT_WORDS       = 256;
static const int          DISPATCH_WORDS       = 256;
static const unsigned int ALL_NIBBLE_BITS      = 017;
static const double       FRAME_MILLIS         = 20;
static const double       DRAW_MILLIS          = 4;
static const int          CYCLES_IN_TEN_MILLIS = 58823;
static const int          FRAMES_IN_ONE_SECOND = 50;

class AltoAlanSessionHostSpy : public AltoAlanSessionHost {
private:
  double _nowMillis;

public:
  std::vector<std::string> shown;
  std::vector<Speed>       speeds;
  std::vector<bool>        drive0Loaded;
  std::string              haltReason;
  long long                haltCycles;

  AltoAlanSessionHostSpy() :
    _nowMillis(0),
    shown(),
    speeds(),
    drive0Loaded(),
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

  void showActivity(const AltoIIActivity& activity, bool halted) override {
    shown.push_back(halted ? "activity halted" : "activity");
    drive0Loaded.push_back(activity.lights(DiskUnit::DP0).isLoaded());
  }

  void showHalt(const std::string& reason, long long cycles) override {
    shown.push_back("halt");
    haltReason = reason;
    haltCycles = cycles;
  }

};

static void eraseDispatchAndConstantPROMs(PROMImagesFake* proms) {
  for (const char* prom : CONSTANT_PROMS) {
    proms->erase(prom, CONSTANT_WORDS);
  }
  proms->erase(DISPATCH_PROM, DISPATCH_WORDS);
}

static PROMImagesFake erasedPROMs() {
  PROMImagesFake proms;
  for (const char* prom : MICROCODE_PROMS) {
    proms.erase(prom, MICROCODE_WORDS);
  }
  eraseDispatchAndConstantPROMs(&proms);
  return proms;
}

static PROMImagesFake runningPROMs() {
  PROMImagesFake proms;
  for (const char* prom : MICROCODE_PROMS) {
    proms.erase(prom, MICROCODE_WORDS);
    for (int address = 0; address < MICROCODE_WORDS; address++) {
      proms.store(prom, address, ALL_NIBBLE_BITS);
    }
  }
  eraseDispatchAndConstantPROMs(&proms);
  return proms;
}

TEST_CASE("AltoAlanSession runs no cycles in its first step, then those a real Alto runs in the host's time since the previous step") {
  const PROMImagesFake       proms = runningPROMs();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  AltoAlanSessionHostSpy     host;
  AltoAlanSession            session(&proms, &system, &controlRAM, &host);
  session.step();
  CHECK(session.cycles() == 0);
  host.setNowMillis(10);
  session.step();
  CHECK(session.cycles() == CYCLES_IN_TEN_MILLIS);
  CHECK(!session.isHalted());
}

TEST_CASE("AltoAlanSession shows the host each frame it ran, then the frame's activity") {
  const PROMImagesFake           proms = runningPROMs();
  const AltoIIXMSystem           system;
  const OneKRAMConfiguration     controlRAM;
  AltoAlanSessionHostSpy         host;
  AltoAlanSession                session(&proms, &system, &controlRAM, &host);
  const std::vector<std::string> expected = { "frame", "activity", "frame", "activity" };
  session.step();
  host.setNowMillis(FRAME_MILLIS);
  session.step();
  CHECK(host.shown == expected);
}

TEST_CASE("AltoAlanSession shows the host its speed once a second, from frame start to frame start, with the time a frame took to run and be shown") {
  const PROMImagesFake       proms = runningPROMs();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  AltoAlanSessionHostSpy     host;
  AltoAlanSession            session(&proms, &system, &controlRAM, &host);
  for (int frame = 0; frame <= FRAMES_IN_ONE_SECOND; frame++) {
    host.setNowMillis(frame * FRAME_MILLIS);
    session.step();
  }
  REQUIRE(host.speeds.size() == 1);
  CHECK(host.speeds[0].realTimeRatio() == doctest::Approx(1.0).epsilon(0.001));
  CHECK(host.speeds[0].millisPerFrame() == doctest::Approx(DRAW_MILLIS));
  CHECK(host.shown[host.shown.size() - 2] == "speed");
}

TEST_CASE("AltoAlanSession elapses the host's PacedInput by the cycles it runs: a key pressed and released between two steps is released once held two fields") {
  const PROMImagesFake       proms = runningPROMs();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  AltoAlanSessionHostSpy     host;
  AltoAlanSession            session(&proms, &system, &controlRAM, &host);
  session.step();
  session.input()->pacer()->keyDown(AltoKey::A);
  session.input()->pacer()->keyUp(AltoKey::A);
  CHECK(session.input()->pacer()->hasWaitingChanges());
  host.setNowMillis(RealTimePacer::MAX_FRAME_MILLIS);
  session.step();
  CHECK(!session.input()->pacer()->hasWaitingChanges());
}

TEST_CASE("AltoAlanSession loads a pack in a drive, so the frame's activity shows the drive loaded") {
  const PROMImagesFake       proms = runningPROMs();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  AltoAlanSessionHostSpy     host;
  AltoAlanSession            session(&proms, &system, &controlRAM, &host);
  DiskPackFake               pack;
  session.step();
  session.loadPack(DiskUnit::DP0, &pack);
  session.step();
  CHECK(host.drive0Loaded == std::vector<bool>({ false, true }));
}

TEST_CASE("AltoAlanSession gives the host its screen, the Alto's frame buffer of 606 by 808 points, all black before the display controller draws") {
  const int                  points    = 606;
  const int                  scanlines = 808;
  const unsigned short       allBlack  = 0177777;
  const PROMImagesFake       proms     = runningPROMs();
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  AltoAlanSessionHostSpy     host;
  const AltoAlanSession      session(&proms, &system, &controlRAM, &host);
  CHECK(session.screen()->width() == points);
  CHECK(session.screen()->height() == scanlines);
  CHECK(session.screen()->word(scanlines - 1, 0) == allBlack);
}

TEST_CASE("AltoAlanSession tells the host once that the Alto halted, why and at which cycle, after the frame and its activity, and runs no more cycles") {
  const PROMImagesFake           proms = erasedPROMs();
  const AltoIIXMSystem           system;
  const OneKRAMConfiguration     controlRAM;
  AltoAlanSessionHostSpy         host;
  AltoAlanSession                session(&proms, &system, &controlRAM, &host);
  const std::vector<std::string> expected = { "frame", "activity", "frame", "activity halted", "halt", "frame", "activity halted" };
  session.step();
  host.setNowMillis(FRAME_MILLIS);
  session.step();
  host.setNowMillis(2 * FRAME_MILLIS);
  session.step();
  CHECK(session.isHalted());
  CHECK(host.haltReason == session.haltReason());
  CHECK(host.haltReason != "");
  CHECK(host.haltCycles == session.cycles());
  CHECK(host.shown == expected);
}
