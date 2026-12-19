#include "doctest.h"

#include "acceptance/AltoFonts.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/InterimOutputs.hpp"
#include "acceptance/NewDispatchPROMFile.hpp"
#include "audio/AudioDAC.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/MicroInstructionBank.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "cpu/Task.hpp"
#include "disk/DiskUnit.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"
#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"
#include "input/KeySchedule.hpp"
#include "input/MouseButton.hpp"
#include "memory/XMMainMemory.hpp"
#include "platform/FrameBufferPNGFile.hpp"
#include "progress/CycleProgress.hpp"
#include "progress/SteadyClock.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"
#include "screen/ScreenText.hpp"
#include "system/AltoII.hpp"

#include <filesystem>
#include <iostream>


TEST_SUITE_BEGIN("acceptance");

static const bool WITHOUT_XMSMALL = !AltoIIPROMs::present() || !AltoIIDisks::present("xmsmall.dsk") || !AltoFonts::present();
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
  AltoII&       _alto;
  KeySchedule&  _schedule;
  SteadyClock   _clock;
  CycleProgress _progress;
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
      _emulatorCyclesInRAM0 += emulatorRunsFromRAM0() ? 1 : 0;
      _alto.cycle();
      _progress.cycled();
    }
    _schedule.playUntil(_cycle);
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

TEST_CASE("Alto II boots Smalltalk-76 from xmsmall.dsk: at microcycle 60000000 the Executive shows its banner, \"Alto Executive/12\" in Gacha12, and \"resume xmsmall.boot\" and RETURN are typed from then, each key down 200000 microcycles and up 200000; by 128000000 the emulator task has run Smalltalk-76's microcode from RAM0 and the screen shows, in Cream10, \"user quit\" (build/InterimTests/smalltalk-76.png); then the mouse moves every way from 150000000 and clicks RED and YELLOW, and MOUSEX and MOUSEY hold where the moves take it, 145 and 30 by 164000000 and 145 and 50 by 174000000 (build/InterimTests/smalltalk-76-mouse.png); then a RED click in the Classes window, held 1000000 microcycles, lists the class categories by 200000000, among them AllClasses, SystemOrganization, 'Kernel Classes' and 'Numbers' (build/InterimTests/smalltalk-76-class-categories.png), and a RED click on 'Numbers', held 1000000 microcycles, selects it and lists its classes by 225000000, among them Float, Integer, LargeInteger, MachineDouble and Natural (build/InterimTests/smalltalk-76-classes.png)" * doctest::skip(WITHOUT_XMSMALL)) {
  const int                 cycles           = 128000000;
  const int                 movedCycle       = 164000000;
  const int                 clickedCycle     = 174000000;
  const unsigned short      movedMouseX      = 145;
  const unsigned short      movedMouseY      = 30;
  const unsigned short      clickedMouseY    = 50;
  const int                 categoriesCycle  = 200000000;
  const int                 classesCycle     = 225000000;
  const unsigned short      classesMouseX    = 130;
  const unsigned short      categoriesMouseY = 150;
  const unsigned short      classesMouseY    = 155;
  const ALFont              gacha12          = ALFontFile::read(AltoFonts::gacha12VeryThin());
  const ALFont              cream10          = ALFontFile::read(AltoFonts::cream10());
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
  TypedRun                  run(alto, schedule, classesCycle);
  const ScreenText          executive(alto.frameBuffer(), gacha12);
  const ScreenText          smalltalk(alto.frameBuffer(), cream10);
  alto.configureDispatchPROM(dispatch.prom());
  alto.loadPack(DiskUnit::DP0, &pack);
  alto.connectMouse(devices.mouse());
  typeResumeXMSmallBoot(schedule);
  run.runUntil(TYPING_CYCLE);
  CHECK(executive.shows("Alto Executive/12"));
  run.runUntil(cycles);
  const std::string png = InterimOutputs::path("smalltalk-76.png");
  FrameBufferPNGFile::write(png, alto.frameBuffer());
  MESSAGE("the Smalltalk-76 screen is in " << png);
  CHECK(run.emulatorCyclesInRAM0() > 0);
  CHECK(smalltalk.shows("user quit"));
  CHECK(std::filesystem::is_regular_file(png));
  moveTheMouseEveryWay(run, devices);
  run.runUntil(movedCycle);
  CHECK(mainMemory.read(MOUSEX) == movedMouseX);
  CHECK(mainMemory.read(MOUSEY) == movedMouseY);
  clickRedThenHoldYellowAndMove(run, devices);
  run.runUntil(clickedCycle);
  const std::string mousePNG = InterimOutputs::path("smalltalk-76-mouse.png");
  FrameBufferPNGFile::write(mousePNG, alto.frameBuffer());
  MESSAGE("the Smalltalk-76 screen after the mouse moves is in " << mousePNG);
  CHECK(mainMemory.read(MOUSEX) == movedMouseX);
  CHECK(mainMemory.read(MOUSEY) == clickedMouseY);
  CHECK(std::filesystem::is_regular_file(mousePNG));
  clickRedOnTheClassCategories(run, devices);
  run.runUntil(categoriesCycle);
  const std::string categoriesPNG = InterimOutputs::path("smalltalk-76-class-categories.png");
  FrameBufferPNGFile::write(categoriesPNG, alto.frameBuffer());
  MESSAGE("the Smalltalk-76 class categories are in " << categoriesPNG);
  CHECK(smalltalk.shows("AllClasses"));
  CHECK(smalltalk.shows("SystemOrganization"));
  CHECK(smalltalk.shows("'Kernel Classes'"));
  CHECK(smalltalk.shows("'Numbers'"));
  CHECK(mainMemory.read(MOUSEX) == classesMouseX);
  CHECK(mainMemory.read(MOUSEY) == categoriesMouseY);
  CHECK(std::filesystem::is_regular_file(categoriesPNG));
  clickRedOnNumbers(run, devices);
  run.runUntil(classesCycle);
  const std::string classesPNG = InterimOutputs::path("smalltalk-76-classes.png");
  FrameBufferPNGFile::write(classesPNG, alto.frameBuffer());
  MESSAGE("the Smalltalk-76 classes of 'Numbers' are in " << classesPNG);
  CHECK(smalltalk.showsInverse("'Numbers'"));
  CHECK(smalltalk.shows("Float"));
  CHECK(smalltalk.shows("Integer"));
  CHECK(smalltalk.shows("LargeInteger"));
  CHECK(smalltalk.shows("MachineDouble"));
  CHECK(smalltalk.shows("Natural"));
  CHECK(mainMemory.read(MOUSEX) == classesMouseX);
  CHECK(mainMemory.read(MOUSEY) == classesMouseY);
  CHECK(std::filesystem::is_regular_file(classesPNG));
}

TEST_SUITE_END();
