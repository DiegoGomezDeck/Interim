#include "doctest.h"

#include "acceptance/AltoFonts.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/InterimOutputs.hpp"
#include "acceptance/KeySchedule.hpp"
#include "acceptance/NewDispatchPROMFile.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/MicroInstructionBank.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "cpu/ThreeKRAMConfiguration.hpp"
#include "disk/DiskUnit.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"
#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"
#include "input/MouseHand.hpp"
#include "memory/XMMainMemory.hpp"
#include "microcode/Task.hpp"
#include "platform/FrameBufferPNGFile.hpp"
#include "progress/CycleProgress.hpp"
#include "progress/SteadyClock.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"
#include "screen/ScreenText.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoIIXMSystemType.hpp"

#include <filesystem>
#include <iostream>


TEST_SUITE_BEGIN("acceptance");

static const AltoIIXMSystemType ALTO_II_XM;

static const bool WITHOUT_MASTSTLK          = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("maststlk.dsk") || !AltoFonts::present();
static const int  SMALLTALK_80_TYPING_CYCLE = 80000000;
static const int  SMALLTALK_80_KEY_DOWN     = 200000;
static const int  SMALLTALK_80_KEY_UP       = 200000;
static const int  BANK_COUNT                = 4;
static const int  MOUSEX                    = 0424;
static const int  MOUSEY                    = 0425;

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
  AltoHardware& _alto;
  KeySchedule&  _schedule;
  MouseHand&    _mouseHand;
  SteadyClock   _clock;
  CycleProgress _progress;
  int           _cycle;
  int           _emulatorCycles[BANK_COUNT];

  void countEmulatorBank() {
    if (_alto.processor().onDeckTask() == Task::EMULATOR) {
      _emulatorCycles[(int) _alto.processor().bank(Task::EMULATOR)]++;
    }
  }

public:
  ThreeKRAMRun(AltoHardware& alto, KeySchedule& schedule, MouseHand& mouseHand, int cycles) :
    _alto(alto),
    _schedule(schedule),
    _mouseHand(mouseHand),
    _clock(),
    _progress(std::cout, _clock, cycles, CycleProgress::TEN_MILLION),
    _cycle(0)
  {
    for (int bank = 0; bank < BANK_COUNT; bank++) {
      _emulatorCycles[bank] = 0;
    }
  }

  int emulatorCycles(MicroInstructionBank bank) const {
    return _emulatorCycles[(int) bank];
  }

  void moveMouse(int dx, int dy) {
    _mouseHand.move(dx, dy);
  }

  void runUntil(int cycle) {
    for (; _cycle < cycle; _cycle++) {
      _schedule.playUntil(_cycle);
      countEmulatorBank();
      _alto.cycle();
      _mouseHand.elapse(1);
      _progress.cycled();
    }
    _schedule.playUntil(_cycle);
  }

};

static void moveTheMouse(ThreeKRAMRun& run) {
  run.runUntil(230000000);
  run.moveMouse(120, 40);
  run.runUntil(231000000);
  run.moveMouse(-20, 30);
}

TEST_CASE("Alto II with the 3K RAM option loads Smalltalk-80 from maststlk.dsk: at microcycle 80000000 the Executive shows its banner, \"Alto Executive/12\" in Gacha10, and \"altost80 altost80feb8.im\" and RETURN are typed from then, each key down 200000 microcycles and up 200000; by 250000000 the emulator task has run Smalltalk-80's microcode from RAM0, RAM1 and RAM2, the screen shows Smalltalk-80's own lines in Cream10, \"Changes init\", \"a HashSet\", \"Changes contents\", \"pass 2\" and \"Tracing . . .\" (build/InterimTests/smalltalk-80.png), and MOUSEX and MOUSEY hold where the mouse moves from 230000000 take it, 100 and 70" * doctest::skip(WITHOUT_MASTSTLK)) {
  const int                    cycles      = 250000000;
  const unsigned short         movedMouseX = 100;
  const unsigned short         movedMouseY = 70;
  const ALFont                 gacha10     = ALFontFile::read(AltoFonts::gacha10());
  const ALFont                 cream10     = ALFontFile::read(AltoFonts::cream10());
  const ThreeKRAMConfiguration threeKRAM;
  const PROMImageFiles         proms(AltoIIPROMs::folder());
  const MicroInstructionROM    rom(&proms);
  const ConstantROM            constants(&proms);
  const NewDispatchPROMFile    dispatch;
  DiskPackFile                 pack(AltoIIDisks::goodDiabloPath("maststlk.dsk"));
  InputDevices                 devices;
  XMMainMemory                 mainMemory(&devices);
  AltoHardware                 alto(&rom, &constants, &mainMemory, &ALTO_II_XM, &threeKRAM, dispatch.prom(), AltoHardware::DEFAULT_HOST_ADDRESS);
  MouseHand                    mouseHand(devices.mouse());
  KeySchedule                  schedule(&devices, SMALLTALK_80_TYPING_CYCLE, SMALLTALK_80_KEY_DOWN, SMALLTALK_80_KEY_UP);
  ThreeKRAMRun                 run(alto, schedule, mouseHand, cycles);
  const ScreenText             executive(alto.frameBuffer(), gacha10);
  const ScreenText             smalltalk(alto.frameBuffer(), cream10);
  alto.loadPack(DiskUnit::DP0, &pack);
  alto.connectMouse(devices.mouse());
  typeAltoST80(schedule);
  run.runUntil(SMALLTALK_80_TYPING_CYCLE);
  CHECK(executive.shows("Alto Executive/12"));
  moveTheMouse(run);
  run.runUntil(cycles);
  const std::string png = InterimOutputs::path("smalltalk-80.png");
  FrameBufferPNGFile::write(png, alto.frameBuffer());
  MESSAGE("the Smalltalk-80 screen is in " << png);
  CHECK(run.emulatorCycles(MicroInstructionBank::RAM0) > 0);
  CHECK(run.emulatorCycles(MicroInstructionBank::RAM1) > 0);
  CHECK(run.emulatorCycles(MicroInstructionBank::RAM2) > 0);
  CHECK(smalltalk.shows("Changes init"));
  CHECK(smalltalk.shows("a HashSet"));
  CHECK(smalltalk.shows("Changes contents"));
  CHECK(smalltalk.shows("pass 2"));
  CHECK(smalltalk.shows("Tracing . . ."));
  CHECK(mainMemory.read(MOUSEX) == movedMouseX);
  CHECK(mainMemory.read(MOUSEY) == movedMouseY);
  CHECK(std::filesystem::is_regular_file(png));
}

TEST_SUITE_END();
