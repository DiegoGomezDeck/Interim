#include "doctest.h"

#include "acceptance/InterimOutputs.hpp"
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


TEST_SUITE_BEGIN("acceptance");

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
  run.runUntil(179000000);
  devices.mouseButtonUp(MouseButton::RED);
}

static void clickRedOnNumbers(TypedRun& run, InputDevices& devices) {
  devices.mouseMoved(0, 5);
  run.runUntil(201000000);
  devices.mouseButtonDown(MouseButton::RED);
  run.runUntil(202000000);
  devices.mouseButtonUp(MouseButton::RED);
}

TEST_CASE("Alto II boots Smalltalk-76 from xmsmall.dsk cycle-exact against ContrAlto 2: \"resume xmsmall.boot\" and RETURN typed at the Executive from microcycle 60000000, each key down 200000 microcycles and up 200000; the emulator task loads the control RAM with WRTRAM from microcycle 93572579 and runs from RAM0 after SWMODE from 95374835, each RDRAM and WRTRAM stopping the system clock for one cycle as in the local ContrAlto 2 oracle patch; at 128000000 the Smalltalk-76 screen equals ContrAlto 2's; written to build/InterimTests/smalltalk-76.png; then the mouse moves every way from 150000000, paced as ContrAlto 2 paces it, and clicks RED and YELLOW: at 174000000 the cursor and the screen equal ContrAlto 2's; written to build/InterimTests/smalltalk-76-mouse.png; then a RED click in the Classes window, held 1000000 microcycles, lists the class categories at 200000000 (build/InterimTests/smalltalk-76-class-categories.png) and a RED click on 'Numbers', held 1000000 microcycles, lists its classes at 225000000 (build/InterimTests/smalltalk-76-classes.png), both equal to ContrAlto 2's" * doctest::skip(WITHOUT_XMSMALL)) {
  const int                 cycles                = 128000000;
  const int                 movedCycle            = 164000000;
  const int                 clickedCycle          = 174000000;
  const unsigned short      movedMouseX           = 145;
  const unsigned short      movedMouseY           = 30;
  const unsigned short      clickedMouseY         = 50;
  const int                 categoriesCycle       = 200000000;
  const int                 classesCycle          = 225000000;
  const unsigned short      classesMouseX         = 130;
  const unsigned short      categoriesMouseY      = 150;
  const unsigned short      classesMouseY         = 155;
  const int                 loadingCycle          = 94000000;
  const int                 firstWRTRAMCycle      = 93572579;
  const int                 wrtramAddress         = 01062;
  const int                 swmodeCycle           = 95374833;
  const int                 firstRAM0Cycle        = 95374835;
  const int                 contrAltoCyclesInRAM0 = 2252868;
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
  run.checkState(0x97E8CFC7u, 0x3066FC3Du, 0xE2CEEDE2u, 0x8D35F4B0u, 0xF18CF414u);
  run.runUntil(firstWRTRAMCycle);
  CHECK(alto.processor().onDeckTask() == Task::EMULATOR);
  CHECK(alto.processor().onDeckAddress() == wrtramAddress);
  CHECK(alto.processor().bank(Task::EMULATOR) == MicroInstructionBank::ROM0);
  CHECK(rom.read(wrtramAddress).f1() == wrtram);
  run.runUntil(loadingCycle);
  run.checkState(0x4F626981u, 0x0CF821DBu, 0xE2CEEDE2u, 0x8A5B856Cu, 0xA936C6CDu);
  run.runUntil(swmodeCycle);
  CHECK(alto.processor().onDeckTask() == Task::EMULATOR);
  CHECK(rom.read(alto.processor().onDeckAddress()).f1() == swmode);
  run.runUntil(firstRAM0Cycle - 1);
  CHECK(alto.processor().bank(Task::EMULATOR) == MicroInstructionBank::ROM0);
  run.runUntil(firstRAM0Cycle);
  CHECK(alto.processor().bank(Task::EMULATOR) == MicroInstructionBank::RAM0);
  run.runUntil(cycles);
  const std::string png = InterimOutputs::path("smalltalk-76.png");
  FrameBufferPNGFile::write(png, alto.frameBuffer());
  MESSAGE("the Smalltalk-76 screen is in " << png);
  run.checkState(0xAF21E2A8u, 0xC937196Fu, 0xEA3FBB8Fu, 0x642D7ADCu, 0x3FBAE7E2u);
  CHECK(run.emulatorCyclesInRAM0() == contrAltoCyclesInRAM0);
  CHECK(std::filesystem::is_regular_file(png));
  moveTheMouseEveryWay(run, devices);
  run.runUntil(movedCycle);
  run.checkState(0x7260DA1Bu, 0xD4ADBCE3u, 0x89FF351Au, 0x2669C6DFu, 0x80EC6EF3u);
  CHECK(mainMemory.read(MOUSEX) == movedMouseX);
  CHECK(mainMemory.read(MOUSEY) == movedMouseY);
  clickRedThenHoldYellowAndMove(run, devices);
  run.runUntil(clickedCycle);
  const std::string mousePNG = InterimOutputs::path("smalltalk-76-mouse.png");
  FrameBufferPNGFile::write(mousePNG, alto.frameBuffer());
  MESSAGE("the Smalltalk-76 screen after the mouse moves is in " << mousePNG);
  run.checkState(0x3A69202Au, 0x7D7D78BCu, 0x250B6A0Eu, 0x9D64E370u, 0xB2E4EF13u);
  CHECK(mainMemory.read(MOUSEX) == movedMouseX);
  CHECK(mainMemory.read(MOUSEY) == clickedMouseY);
  CHECK(std::filesystem::is_regular_file(mousePNG));
  clickRedOnTheClassCategories(run, devices);
  run.runUntil(categoriesCycle);
  const std::string categoriesPNG = InterimOutputs::path("smalltalk-76-class-categories.png");
  FrameBufferPNGFile::write(categoriesPNG, alto.frameBuffer());
  MESSAGE("the Smalltalk-76 class categories are in " << categoriesPNG);
  run.checkState(0x31D1AD8Bu, 0x59D99FDEu, 0x53C280DAu, 0xCD9364F3u, 0x46C6662Cu);
  CHECK(mainMemory.read(MOUSEX) == classesMouseX);
  CHECK(mainMemory.read(MOUSEY) == categoriesMouseY);
  CHECK(std::filesystem::is_regular_file(categoriesPNG));
  clickRedOnNumbers(run, devices);
  run.runUntil(classesCycle);
  const std::string classesPNG = InterimOutputs::path("smalltalk-76-classes.png");
  FrameBufferPNGFile::write(classesPNG, alto.frameBuffer());
  MESSAGE("the Smalltalk-76 classes of 'Numbers' are in " << classesPNG);
  run.checkState(0xDF9A6791u, 0x7832EE93u, 0x36806961u, 0x12D0B1D8u, 0xAAA50623u);
  CHECK(mainMemory.read(MOUSEX) == classesMouseX);
  CHECK(mainMemory.read(MOUSEY) == classesMouseY);
  CHECK(std::filesystem::is_regular_file(classesPNG));
}

TEST_SUITE_END();
