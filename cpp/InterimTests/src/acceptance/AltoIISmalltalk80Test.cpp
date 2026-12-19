#include "doctest.h"

#include "acceptance/InterimOutputs.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIHashes.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/NewDispatchPROMFile.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/MicroInstructionBank.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "cpu/Task.hpp"
#include "cpu/ThreeKRAMConfiguration.hpp"
#include "disk/DiskUnit.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"
#include "hashing/FNV1a.hpp"
#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"
#include "input/KeySchedule.hpp"
#include "memory/XMMainMemory.hpp"
#include "platform/FrameBufferPNGFile.hpp"
#include "progress/CycleProgress.hpp"
#include "progress/SteadyClock.hpp"
#include "system/AltoII.hpp"

#include <filesystem>
#include <iostream>


TEST_SUITE_BEGIN("acceptance");

static const bool WITHOUT_MASTSTLK          = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("maststlk.dsk");
static const int  SMALLTALK_80_TYPING_CYCLE = 80000000;
static const int  SMALLTALK_80_KEY_DOWN     = 200000;
static const int  SMALLTALK_80_KEY_UP       = 200000;
static const int  BANK_COUNT                = 4;

static void typeAltoST80(KeySchedule& schedule) {
  const AltoKey keys[] = { AltoKey::A, AltoKey::L, AltoKey::T, AltoKey::O, AltoKey::S, AltoKey::T, AltoKey::DIGIT_8, AltoKey::DIGIT_0,
                           AltoKey::SPACE,
                           AltoKey::A, AltoKey::L, AltoKey::T, AltoKey::O, AltoKey::S, AltoKey::T, AltoKey::DIGIT_8, AltoKey::DIGIT_0,
                           AltoKey::F, AltoKey::E, AltoKey::B, AltoKey::DIGIT_8, AltoKey::PERIOD, AltoKey::I, AltoKey::M,
                           AltoKey::RETURN };
  for (const AltoKey key : keys) {
    schedule.type(key);
  }
}

class ThreeKRAMRun {
private:
  AltoII&             _alto;
  const XMMainMemory& _mainMemory;
  KeySchedule&        _schedule;
  SteadyClock         _clock;
  CycleProgress       _progress;
  FNV1a               _trace;
  int                 _cycle;
  int                 _emulatorCycles[BANK_COUNT];
  int                 _firstEmulatorCycle[BANK_COUNT];

  void countEmulatorBank() {
    if (_alto.processor().onDeckTask() != Task::EMULATOR) {
      return;
    }
    const int bank = (int) _alto.processor().bank(Task::EMULATOR);
    if (_emulatorCycles[bank] == 0) {
      _firstEmulatorCycle[bank] = _cycle;
    }
    _emulatorCycles[bank]++;
  }

public:
  ThreeKRAMRun(AltoII& alto, const XMMainMemory& mainMemory, KeySchedule& schedule, int cycles) :
    _alto(alto),
    _mainMemory(mainMemory),
    _schedule(schedule),
    _clock(),
    _progress(std::cout, _clock, cycles, CycleProgress::TEN_MILLION),
    _trace(),
    _cycle(0)
  {
    for (int bank = 0; bank < BANK_COUNT; bank++) {
      _emulatorCycles[bank]     = 0;
      _firstEmulatorCycle[bank] = -1;
    }
  }

  int emulatorCycles(MicroInstructionBank bank) const {
    return _emulatorCycles[(int) bank];
  }

  int firstEmulatorCycle(MicroInstructionBank bank) const {
    return _firstEmulatorCycle[(int) bank];
  }

  void runUntil(int cycle) {
    for (; _cycle < cycle; _cycle++) {
      _schedule.playUntil(_cycle);
      AltoIIHashes::addState(_trace, _alto.processor());
      countEmulatorBank();
      _alto.cycle();
      _progress.cycled();
    }
    _schedule.playUntil(_cycle);
  }

  void finish() {
    countEmulatorBank();
  }

  void checkState(unsigned int contrAltoTrace, unsigned int contrAltoFinal, unsigned int contrAltoS, unsigned int contrAltoMemory, unsigned int contrAltoFrame) {
    FNV1a trace = _trace;
    AltoIIHashes::addState(trace, _alto.processor());
    CHECK(trace.hash() == contrAltoTrace);
    CHECK(AltoIIHashes::state(_alto.processor()) == contrAltoFinal);
    CHECK(AltoIIHashes::s(_alto.processor()) == contrAltoS);
    CHECK(AltoIIHashes::memory(_mainMemory) == contrAltoMemory);
    CHECK(AltoIIHashes::frame(_alto.frameBuffer()) == contrAltoFrame);
  }

};

TEST_CASE("Alto II with the 3K RAM option loads Smalltalk-80 from maststlk.dsk cycle-exact against ContrAlto 2's ThreeKRam: \"altost80 altost80feb8.im\" and RETURN typed at the Executive from microcycle 80000000, each key down 200000 microcycles and up 200000; the emulator runs from RAM0 from microcycle 97391934, from RAM1 from 187676212 and from RAM2 from 187676658, each RDRAM and WRTRAM stopping the system clock for one cycle as in the local ContrAlto 2 oracle patch; at 201000000 the Smalltalk-80 screen equals ContrAlto 2's; written to build/InterimTests/smalltalk-80.png" * doctest::skip(WITHOUT_MASTSTLK)) {
  const int                    cycles                = 201000000;
  const int                    contrAltoCyclesInROM0 = 156594520;
  const int                    contrAltoCyclesInRAM0 = 1271633;
  const int                    contrAltoCyclesInRAM1 = 1477563;
  const int                    contrAltoCyclesInRAM2 = 1293991;
  const int                    firstRAM0Cycle        = 97391934;
  const int                    firstRAM1Cycle        = 187676212;
  const int                    firstRAM2Cycle        = 187676658;
  const ThreeKRAMConfiguration threeKRAM;
  const PROMImageFiles         proms(AltoIIPROMs::folder());
  const MicroInstructionROM    rom(&proms);
  const ConstantROM            constants(&proms);
  const NewDispatchPROMFile    dispatch;
  DiskPackFile                 pack(AltoIIDisks::goodDiabloPath("maststlk.dsk"));
  InputDevices                 devices;
  XMMainMemory                 mainMemory(&devices);
  AltoII                       alto(&rom, &constants, &mainMemory, AltoII::DEFAULT_HOST_ADDRESS);
  KeySchedule                  schedule(&devices, SMALLTALK_80_TYPING_CYCLE, SMALLTALK_80_KEY_DOWN, SMALLTALK_80_KEY_UP);
  ThreeKRAMRun                 run(alto, mainMemory, schedule, cycles);
  alto.configureDispatchPROM(dispatch.prom());
  alto.configureControlMemory(&threeKRAM);
  alto.loadPack(DiskUnit::DP0, &pack);
  alto.connectMouse(devices.mouse());
  typeAltoST80(schedule);
  run.runUntil(SMALLTALK_80_TYPING_CYCLE);
  run.checkState(0x2BACD19Du, 0xA55146EEu, 0xE2CEEDE2u, 0x477BB750u, 0xD688E1D7u);
  run.runUntil(cycles);
  run.finish();
  const std::string png = InterimOutputs::path("smalltalk-80.png");
  FrameBufferPNGFile::write(png, alto.frameBuffer());
  MESSAGE("the Smalltalk-80 screen is in " << png);
  run.checkState(0x371CA7E6u, 0xE38FC5C8u, 0x1D6A62ACu, 0x6B27DA5Fu, 0x3AAE55F9u);
  CHECK(run.emulatorCycles(MicroInstructionBank::ROM0)     == contrAltoCyclesInROM0);
  CHECK(run.emulatorCycles(MicroInstructionBank::RAM0)     == contrAltoCyclesInRAM0);
  CHECK(run.emulatorCycles(MicroInstructionBank::RAM1)     == contrAltoCyclesInRAM1);
  CHECK(run.emulatorCycles(MicroInstructionBank::RAM2)     == contrAltoCyclesInRAM2);
  CHECK(run.firstEmulatorCycle(MicroInstructionBank::RAM0) == firstRAM0Cycle);
  CHECK(run.firstEmulatorCycle(MicroInstructionBank::RAM1) == firstRAM1Cycle);
  CHECK(run.firstEmulatorCycle(MicroInstructionBank::RAM2) == firstRAM2Cycle);
  CHECK(std::filesystem::is_regular_file(png));
}

TEST_SUITE_END();
