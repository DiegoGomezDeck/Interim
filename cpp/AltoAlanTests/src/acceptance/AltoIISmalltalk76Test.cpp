#include "doctest.h"

#include "acceptance/AltoAlanOutputs.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIHashes.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/MicroInstructionBank.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "cpu/RAMRelatedFunctions.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/Task.hpp"
#include "disk/DiskUnit.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"
#include "hashing/FNV1a.hpp"
#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"
#include "input/KeySchedule.hpp"
#include "platform/FrameBufferPNGFile.hpp"
#include "progress/CycleProgress.hpp"
#include "progress/SteadyClock.hpp"
#include "system/AltoII.hpp"

#include <filesystem>
#include <iostream>


static const bool WITHOUT_XMSMALL = !AltoIIPROMs::present() || !AltoIIDisks::present("xmsmall.dsk");
static const int  TYPING_CYCLE    = 60000000;
static const int  KEY_DOWN_CYCLES = 200000;
static const int  KEY_UP_CYCLES   = 200000;

static void typeResumeXMSmallBoot(KeySchedule& schedule) {
  const AltoKey keys[] = { AltoKey::R, AltoKey::E, AltoKey::S, AltoKey::U, AltoKey::M, AltoKey::E, AltoKey::SPACE,
                           AltoKey::X, AltoKey::M, AltoKey::S, AltoKey::M, AltoKey::A, AltoKey::L, AltoKey::L,
                           AltoKey::PERIOD, AltoKey::B, AltoKey::O, AltoKey::O, AltoKey::T, AltoKey::RETURN };
  for (const AltoKey key : keys) {
    schedule.type(key);
  }
}

class TypedRun {
private:
  AltoII&       _alto;
  KeySchedule&  _schedule;
  SteadyClock   _clock;
  CycleProgress _progress;
  FNV1a         _trace;
  int           _cycle;
  int           _emulatorCyclesInRAM0;

  bool emulatorRunsFromRAM0() {
    return _alto.processor().onDeckTask() == Task::EMULATOR && _alto.processor().bank(Task::EMULATOR) == MicroInstructionBank::RAM0;
  }

public:
  TypedRun(AltoII& alto, KeySchedule& schedule, int cycles) :
    _alto(alto),
    _schedule(schedule),
    _clock(),
    _progress(std::cout, _clock, cycles, CycleProgress::TEN_MILLION),
    _trace(),
    _cycle(0),
    _emulatorCyclesInRAM0(0)
  {
  }

  int emulatorCyclesInRAM0() const {
    return _emulatorCyclesInRAM0;
  }

  void runUntil(int cycle) {
    for (; _cycle < cycle; _cycle++) {
      _schedule.playUntil(_cycle);
      AltoIIHashes::addState(_trace, _alto.processor());
      _emulatorCyclesInRAM0 += emulatorRunsFromRAM0() ? 1 : 0;
      _alto.cycle();
      _progress.cycled();
    }
    _schedule.playUntil(_cycle);
  }

  void checkState(unsigned int contrAltoTrace, unsigned int contrAltoFinal, unsigned int contrAltoS, unsigned int contrAltoMemory, unsigned int contrAltoFrame) {
    FNV1a trace = _trace;
    AltoIIHashes::addState(trace, _alto.processor());
    CHECK(trace.hash() == contrAltoTrace);
    CHECK(AltoIIHashes::state(_alto.processor()) == contrAltoFinal);
    CHECK(AltoIIHashes::s(_alto.processor()) == contrAltoS);
    CHECK(AltoIIHashes::memory(_alto.mainMemory()) == contrAltoMemory);
    CHECK(AltoIIHashes::frame(_alto.frameBuffer()) == contrAltoFrame);
  }

};

TEST_CASE("Alto II boots Smalltalk-76 from xmsmall.dsk cycle-exact against ContrAlto 2: \"resume xmsmall.boot\" and RETURN typed at the Executive from microcycle 60000000, each key down 200000 microcycles and up 200000; the emulator task loads the control RAM with WRTRAM from microcycle 99455355 and runs from RAM0 after SWMODE from 101257330; at 128000000 the Smalltalk-76 screen equals ContrAlto 2's; written to build/AltoAlanTests/smalltalk-76.png" * doctest::skip(WITHOUT_XMSMALL)) {
  const int                 cycles                = 128000000;
  const int                 loadingCycle          = 100000000;
  const int                 firstWRTRAMCycle      = 99455355;
  const int                 wrtramAddress         = 01062;
  const int                 swmodeCycle           = 101257328;
  const int                 firstRAM0Cycle        = 101257330;
  const int                 contrAltoCyclesInRAM0 = 1936925;
  const SpecialFunction1    wrtram                = RAMRelatedFunctions::WRTRAM;
  const SpecialFunction1    swmode                = RAMRelatedFunctions::SWMODE;
  const PROMImageFiles      proms(AltoIIPROMs::folder());
  const MicroInstructionROM rom(&proms);
  const ConstantROM         constants(&proms);
  DiskPackFile              pack(AltoIIDisks::path("xmsmall.dsk"));
  InputDevices              devices;
  AltoII                    alto(&rom, &constants, &devices);
  KeySchedule               schedule(&devices, TYPING_CYCLE, KEY_DOWN_CYCLES, KEY_UP_CYCLES);
  TypedRun                  run(alto, schedule, cycles);
  alto.loadPack(DiskUnit::DP0, &pack);
  alto.connectMouse(devices.mouse());
  typeResumeXMSmallBoot(schedule);
  run.runUntil(TYPING_CYCLE);
  run.checkState(0x270C3F84u, 0xD14BB4A4u, 0xE2CEEDE2u, 0xD8557D75u, 0x10F28894u);
  run.runUntil(firstWRTRAMCycle);
  CHECK(alto.processor().onDeckTask() == Task::EMULATOR);
  CHECK(alto.processor().onDeckAddress() == wrtramAddress);
  CHECK(alto.processor().bank(Task::EMULATOR) == MicroInstructionBank::ROM0);
  CHECK(rom.read(wrtramAddress).f1() == wrtram);
  run.runUntil(loadingCycle);
  run.checkState(0xCB6B5981u, 0xF3F45663u, 0xE2CEEDE2u, 0xBE8AA0CEu, 0xCAD28F96u);
  run.runUntil(swmodeCycle);
  CHECK(alto.processor().onDeckTask() == Task::EMULATOR);
  CHECK(rom.read(alto.processor().onDeckAddress()).f1() == swmode);
  run.runUntil(firstRAM0Cycle - 1);
  CHECK(alto.processor().bank(Task::EMULATOR) == MicroInstructionBank::ROM0);
  run.runUntil(firstRAM0Cycle);
  CHECK(alto.processor().bank(Task::EMULATOR) == MicroInstructionBank::RAM0);
  run.runUntil(cycles);
  const std::string png = AltoAlanOutputs::path("smalltalk-76.png");
  FrameBufferPNGFile::write(png, alto.frameBuffer());
  MESSAGE("the Smalltalk-76 screen is in " << png);
  run.checkState(0x7F8F2483u, 0x2B855D21u, 0x96FC8BDCu, 0x936487F5u, 0x7A457CCBu);
  CHECK(run.emulatorCyclesInRAM0() == contrAltoCyclesInRAM0);
  CHECK(std::filesystem::is_regular_file(png));
}
