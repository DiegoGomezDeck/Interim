#include "doctest.h"

#include "acceptance/AltoAlanOutputs.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIHashes.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/NewDispatchPROMFile.hpp"
#include "audio/AudioDAC.hpp"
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
#include "input/MouseButton.hpp"
#include "memory/XMMainMemory.hpp"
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
static const int  MOUSEX          = 0424;
static const int  MOUSEY          = 0425;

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
  AltoII&             _alto;
  const XMMainMemory& _mainMemory;
  KeySchedule&        _schedule;
  SteadyClock         _clock;
  CycleProgress       _progress;
  FNV1a               _trace;
  int                 _cycle;
  int                 _emulatorCyclesInRAM0;

  bool emulatorRunsFromRAM0() {
    return _alto.processor().onDeckTask() == Task::EMULATOR && _alto.processor().bank(Task::EMULATOR) == MicroInstructionBank::RAM0;
  }

public:
  TypedRun(AltoII& alto, const XMMainMemory& mainMemory, KeySchedule& schedule, int cycles) :
    _alto(alto),
    _mainMemory(mainMemory),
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
    CHECK(AltoIIHashes::memory(_mainMemory) == contrAltoMemory);
    CHECK(AltoIIHashes::frame(_alto.frameBuffer()) == contrAltoFrame);
  }

};

static void moveTheMouseEveryWay(TypedRun& run, InputDevices& devices) {
  const int moves         = 23;
  const int cycles[moves] = { 150000000, 151000000, 152000000, 153000000, 154000000, 155000000, 156000000, 157000000,
                              158000000, 158000000, 158000000, 158000000, 158000000, 159000000, 160000000, 161000000,
                              161050000, 161100000, 161150000, 161200000, 161250000, 161300000, 161350000 };
  const int dxs[moves]    = { 40, 0, -25, 0, 12, -7, -5, 9, 3, 3, 0, 0, -2, 300, -250, 1, 1, 0, -1, -1, -1, 0, 1 };
  const int dys[moves]    = { 0, 30, 0, -15, -9, 11, -5, 6, 0, 0, 3, 0, 1, 0, -40, 0, 1, 1, 1, 0, -1, -1, -1 };
  for (int move = 0; move < moves; move++) {
    run.runUntil(cycles[move]);
    devices.mouseMoved(dxs[move], dys[move]);
  }
}

static void clickRedThenHoldYellowAndMove(TypedRun& run, InputDevices& devices) {
  run.runUntil(165000000);
  devices.mouseButtonDown(MouseButton::RED);
  run.runUntil(165200000);
  devices.mouseButtonUp(MouseButton::RED);
  run.runUntil(170000000);
  devices.mouseButtonDown(MouseButton::YELLOW);
  run.runUntil(170300000);
  devices.mouseMoved(0, 20);
  run.runUntil(171000000);
  devices.mouseButtonUp(MouseButton::YELLOW);
}

static void clickRedOnTheClassCategories(TypedRun& run, InputDevices& devices) {
  run.runUntil(175000000);
  devices.mouseMoved(-15, 0);
  run.runUntil(176000000);
  devices.mouseMoved(0, 100);
  run.runUntil(178000000);
  devices.mouseButtonDown(MouseButton::RED);
  run.runUntil(178200000);
  devices.mouseButtonUp(MouseButton::RED);
}

static void clickRedOnNumbers(TypedRun& run, InputDevices& devices) {
  devices.mouseMoved(0, 5);
  run.runUntil(201000000);
  devices.mouseButtonDown(MouseButton::RED);
  run.runUntil(201200000);
  devices.mouseButtonUp(MouseButton::RED);
}

TEST_CASE("Alto II boots Smalltalk-76 from xmsmall.dsk cycle-exact against ContrAlto 2: \"resume xmsmall.boot\" and RETURN typed at the Executive from microcycle 60000000, each key down 200000 microcycles and up 200000; the emulator task loads the control RAM with WRTRAM from microcycle 99455355 and runs from RAM0 after SWMODE from 101257330; at 128000000 the Smalltalk-76 screen equals ContrAlto 2's; written to build/AltoAlanTests/smalltalk-76.png; then the mouse moves every way from 150000000, paced as ContrAlto 2 paces it, and clicks RED and YELLOW: at 174000000 the cursor and the screen equal ContrAlto 2's; written to build/AltoAlanTests/smalltalk-76-mouse.png; then a RED click in the Classes window lists the class categories at 200000000 (build/AltoAlanTests/smalltalk-76-class-categories.png) and a RED click on 'Numbers' lists its classes at 225000000 (build/AltoAlanTests/smalltalk-76-classes.png), both equal to ContrAlto 2's" * doctest::skip(WITHOUT_XMSMALL)) {
  const int                 cycles                = 128000000;
  const int                 movedCycle            = 164000000;
  const int                 clickedCycle          = 174000000;
  const unsigned short      movedMouseX           = 145;
  const unsigned short      movedMouseY           = 30;
  const unsigned short      clickedMouseY         = 50;
  const int                 categoriesCycle       = 200000000;
  const int                 classesCycle          = 225000000;
  const unsigned short      classesMouseX         = 130;
  const unsigned short      categoriesMouseY      = 149;
  const unsigned short      classesMouseY         = 154;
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
  const NewDispatchPROMFile dispatch;
  DiskPackFile              pack(AltoIIDisks::path("xmsmall.dsk"));
  InputDevices              devices;
  AudioDAC                  dac(&devices);
  XMMainMemory              mainMemory(&dac);
  AltoII                    alto(&rom, &constants, &mainMemory, AltoII::DEFAULT_HOST_ADDRESS);
  KeySchedule               schedule(&devices, TYPING_CYCLE, KEY_DOWN_CYCLES, KEY_UP_CYCLES);
  TypedRun                  run(alto, mainMemory, schedule, classesCycle);
  alto.configureDispatchPROM(dispatch.prom());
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
  moveTheMouseEveryWay(run, devices);
  run.runUntil(movedCycle);
  run.checkState(0xC5C4C455u, 0x982687D1u, 0x0D9F5D5Au, 0x1D06D891u, 0x3F4963EFu);
  CHECK(mainMemory.read(MOUSEX) == movedMouseX);
  CHECK(mainMemory.read(MOUSEY) == movedMouseY);
  clickRedThenHoldYellowAndMove(run, devices);
  run.runUntil(clickedCycle);
  const std::string mousePNG = AltoAlanOutputs::path("smalltalk-76-mouse.png");
  FrameBufferPNGFile::write(mousePNG, alto.frameBuffer());
  MESSAGE("the Smalltalk-76 screen after the mouse moves is in " << mousePNG);
  run.checkState(0xFAAA96E3u, 0x62095217u, 0xEA12C595u, 0xEACF887Bu, 0x9FB879F3u);
  CHECK(mainMemory.read(MOUSEX) == movedMouseX);
  CHECK(mainMemory.read(MOUSEY) == clickedMouseY);
  CHECK(std::filesystem::is_regular_file(mousePNG));
  clickRedOnTheClassCategories(run, devices);
  run.runUntil(categoriesCycle);
  const std::string categoriesPNG = AltoAlanOutputs::path("smalltalk-76-class-categories.png");
  FrameBufferPNGFile::write(categoriesPNG, alto.frameBuffer());
  MESSAGE("the Smalltalk-76 class categories are in " << categoriesPNG);
  run.checkState(0xD6E5DB5Du, 0xC6292BB0u, 0xEAD89C9Fu, 0x0B98F590u, 0xE71B9758u);
  CHECK(mainMemory.read(MOUSEX) == classesMouseX);
  CHECK(mainMemory.read(MOUSEY) == categoriesMouseY);
  CHECK(std::filesystem::is_regular_file(categoriesPNG));
  clickRedOnNumbers(run, devices);
  run.runUntil(classesCycle);
  const std::string classesPNG = AltoAlanOutputs::path("smalltalk-76-classes.png");
  FrameBufferPNGFile::write(classesPNG, alto.frameBuffer());
  MESSAGE("the Smalltalk-76 classes of 'Numbers' are in " << classesPNG);
  run.checkState(0x38AC48A0u, 0x08FD40EDu, 0xF091815Du, 0xBCCFB900u, 0x5CD6D0BEu);
  CHECK(mainMemory.read(MOUSEX) == classesMouseX);
  CHECK(mainMemory.read(MOUSEY) == classesMouseY);
  CHECK(std::filesystem::is_regular_file(classesPNG));
}
