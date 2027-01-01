#include "doctest.h"

#include "cpu/OneKRAMConfiguration.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "disk/DiskFunctions.hpp"
#include "disk/DiskUnit.hpp"
#include "fakes/AltoIIPROMImagesFake.hpp"
#include "fakes/DiskPackFake.hpp"
#include "fakes/HardwareNoiseSinkSpy.hpp"
#include "fakes/MicroInstructionMemoryFake.hpp"
#include "fakes/MicroWords.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "fakes/PrintingMicrocodeFake.hpp"
#include "fakes/QuietSessionHost.hpp"
#include "fakes/UTILOUTMicrocodeFake.hpp"
#include "session/InterimSession.hpp"
#include "system/AltoIIXMSystem.hpp"
#include "timing/AltoTiming.hpp"
#include "words/Conversions.hpp"

#include <vector>


static const unsigned short STRUCK_A = 0030101;
static const unsigned short RESTORED = 0040000;
static const long long      SECOND   = AltoTiming::CYCLES_PER_SECOND;

class NoisySession {
private:
  const PROMImagesFake       _proms;
  const AltoIIXMSystem       _system;
  const OneKRAMConfiguration _controlRAM;
  QuietSessionHost           _host;

public:
  InterimSession       session;
  HardwareNoiseSinkSpy noises;
  DiskPackFake         pack;

  explicit NoisySession(const PROMImagesFake& proms, const AltoBoards& boards = AltoBoards::none()) :
    _proms(proms),
    _system(),
    _controlRAM(),
    _host(),
    session(&_proms, &_system, &_controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS, boards, &_host),
    noises(),
    pack()
  {
  }

};

static void strikeAnA(InterimSession* session) {
  UTILOUTMicrocodeFake::storeAtUTILOUT(session->machine(), STRUCK_A);
  session->machine()->run(Conversions::lowIntOf(SECOND / 20));
  session->endFrame();
}

static PROMImagesFake seekingToCylinder4() {
  const unsigned int         loadKDATA  = MicroWords::rsel(5) | MicroWords::f1(DiskFunctions::LOAD_KDATA);
  const unsigned int         loadKCOMM  = MicroWords::rsel(6) | MicroWords::f1(DiskFunctions::LOAD_KCOMM);
  const unsigned int         strobe     = MicroWords::f1(DiskFunctions::STROBE);
  const unsigned int         task       = MicroWords::f1(SpecialFunction1::TASK);
  const unsigned int         block      = MicroWords::f1(SpecialFunction1::BLOCK);
  const int                  ksec       = 4;
  const int                  commandAt  = 041;
  const int                  strobeAt   = 042;
  const int                  ksecTaskAt = 043;
  MicroInstructionMemoryFake microcode;
  microcode.store(0, task);
  microcode.store(ksec, loadKDATA | commandAt);
  microcode.store(commandAt, loadKCOMM | strobeAt);
  microcode.store(strobeAt, strobe | ksecTaskAt);
  microcode.store(ksecTaskAt, block | ksecTaskAt);
  return AltoIIPROMImagesFake::holding(microcode);
}

TEST_CASE("InterimSession tells in each frame that its Alto runs, and how many Diablo packs turn in it") {
  NoisySession alto(AltoIIPROMImagesFake::running());
  alto.session.connectNoises(&alto.noises);
  alto.session.step();
  alto.session.loadPack(DiskUnit::DP0, &alto.pack);
  alto.session.step();
  CHECK(alto.noises.sizesOf(HardwareNoise::RUNNING) == std::vector<int>({ 0, 1 }));
}

TEST_CASE("InterimSession tells that its Alto is switched off, and nothing more of it until it is on again") {
  NoisySession alto(AltoIIPROMImagesFake::running());
  alto.session.connectNoises(&alto.noises);
  alto.session.powerOff();
  alto.session.step();
  alto.session.endFrame();
  CHECK(alto.noises.cyclesOf(HardwareNoise::SWITCHED_OFF).size() == 1);
  CHECK(alto.noises.cyclesOf(HardwareNoise::RUNNING).empty());
  alto.session.powerOn();
  alto.session.step();
  CHECK(alto.noises.cyclesOf(HardwareNoise::RUNNING).size() == 1);
}

TEST_CASE("InterimSession of an Alto that waits to be switched on says so to who starts to hear it, so that its disk is heard to gain speed") {
  NoisySession alto(AltoIIPROMImagesFake::running());
  alto.session.powerOff();
  alto.session.connectNoises(&alto.noises);
  CHECK(alto.noises.cyclesOf(HardwareNoise::SWITCHED_OFF).size() == 1);
}

static void seekToCylinder4(NoisySession* alto, DiskPackFake* pack) {
  const int            cycles    = 100;
  const unsigned short cylinder4 = 4 << 3;
  const unsigned short sendadr   = 02000;
  alto->session.connectNoises(&alto->noises);
  alto->session.loadPack(DiskUnit::DP0, pack);
  alto->session.powerOff();
  alto->session.powerOn();
  alto->session.machine()->loadableRegisters().loadR(5, cylinder4);
  alto->session.machine()->loadableRegisters().loadR(6, sendadr);
  for (int cycle = 0; cycle < cycles; cycle++) {
    alto->session.cycle();
  }
}

TEST_CASE("InterimSession tells how many cylinders the heads cross in each seek, and its cycle, after its Alto is switched off and on too") {
  NoisySession alto(seekingToCylinder4());
  seekToCylinder4(&alto, &alto.pack);
  CHECK(alto.noises.sizesOf(HardwareNoise::SEEK) == std::vector<int>({ 4 }));
  CHECK(alto.noises.cyclesOf(HardwareNoise::SEEK)[0] <= 100);
}

TEST_CASE("InterimSession tells the seek of a Diablo 44 apart from the one of a Diablo 31, as it takes less time") {
  DiskPackFake pack44(DiabloModel::MODEL_44.cylinders());
  NoisySession alto(seekingToCylinder4());
  seekToCylinder4(&alto, &pack44);
  CHECK(alto.noises.sizesOf(HardwareNoise::DIABLO_44_SEEK) == std::vector<int>({ 4 }));
  CHECK(alto.noises.sizesOf(HardwareNoise::SEEK).empty());
}

TEST_CASE("InterimSession tells each strike of the HyType printer plugged into its Alto, whichever of the two is connected first") {
  NoisySession before(AltoIIPROMImagesFake::holding(UTILOUTMicrocodeFake()));
  NoisySession after(AltoIIPROMImagesFake::holding(UTILOUTMicrocodeFake()));
  before.session.connectNoises(&before.noises);
  before.session.plugHyTypePrinter();
  after.session.plugHyTypePrinter();
  after.session.connectNoises(&after.noises);
  strikeAnA(&before.session);
  strikeAnA(&after.session);
  CHECK(before.noises.cyclesOf(HardwareNoise::STRIKE).size() == 1);
  CHECK(after.noises.cyclesOf(HardwareNoise::STRIKE).size() == 1);
}

TEST_CASE("InterimSession switched off and on does not wait for what the HyType printer was doing before") {
  NoisySession alto(AltoIIPROMImagesFake::holding(UTILOUTMicrocodeFake()));
  alto.session.connectNoises(&alto.noises);
  alto.session.plugHyTypePrinter();
  UTILOUTMicrocodeFake::storeAtUTILOUT(alto.session.machine(), RESTORED);
  alto.session.powerOff();
  alto.session.powerOn();
  strikeAnA(&alto.session);
  REQUIRE(alto.noises.cyclesOf(HardwareNoise::STRIKE).size() == 1);
  CHECK(alto.noises.cyclesOf(HardwareNoise::STRIKE)[0] < SECOND);
}

TEST_CASE("InterimSession tells in each frame that its Alto's Dover prints, and each sheet at its cycle, after its Alto is switched off and on too") {
  NoisySession alto(AltoIIPROMImagesFake::holding(PrintingMicrocodeFake()), AltoBoards::withOrbit());
  alto.session.connectNoises(&alto.noises);
  alto.session.powerOff();
  alto.session.powerOn();
  alto.session.endFrame();
  CHECK(alto.noises.cyclesOf(HardwareNoise::PRINTING).empty());
  PrintingMicrocodeFake::requestSheetsIn(alto.session.machine());
  alto.session.machine()->run(Conversions::lowIntOf(2 * SECOND));
  alto.session.endFrame();
  CHECK(alto.noises.cyclesOf(HardwareNoise::PRINTING).size() == 1);
  REQUIRE(alto.noises.cyclesOf(HardwareNoise::SHEET).size() == 1);
  CHECK(alto.noises.cyclesOf(HardwareNoise::SHEET)[0] > SECOND);
  CHECK(alto.noises.cyclesOf(HardwareNoise::SHEET)[0] < 2 * SECOND);
}
