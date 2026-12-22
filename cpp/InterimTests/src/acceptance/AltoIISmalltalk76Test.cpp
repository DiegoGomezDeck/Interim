#include "doctest.h"

#include "acceptance/AltoFonts.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/InterimOutputs.hpp"
#include "acceptance/KeySchedule.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "cpu/MicroInstructionBank.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "disk/DiskUnit.hpp"
#include "fakes/OrbitBoard.hpp"
#include "fakes/TridentBoard.hpp"
#include "files/DiskPackFile.hpp"
#include "files/ROMFolderPROMs.hpp"
#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"
#include "input/MouseButton.hpp"
#include "input/MouseHand.hpp"
#include "memory/MainMemory.hpp"
#include "microcode/Task.hpp"
#include "platform/FrameBufferPNGFile.hpp"
#include "progress/CycleProgress.hpp"
#include "progress/SteadyClock.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"
#include "screen/ScreenText.hpp"
#include "system/Alto.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoIIXMSystem.hpp"

#include <filesystem>
#include <iostream>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static const AltoIIXMSystem       ALTO_II_XM;
static const OneKRAMConfiguration ONE_K_RAM;

static const bool WITHOUT_XMSMALL = !AltoIIPROMs::present() || !AltoIIDisks::present("xmsmall.dsk") || !AltoFonts::present();
static const int  TYPING_CYCLE    = 60000000;
static const int  KEY_DOWN_CYCLES = 200000;
static const int  KEY_UP_CYCLES   = 200000;
static const int  FRAME_CYCLES    = 196000;
static const int  QUIT_BOUND      = 200000000;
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
  AltoHardware& _alto;
  KeySchedule&  _schedule;
  MouseHand&    _mouseHand;
  SteadyClock   _clock;
  CycleProgress _progress;
  int           _cycle;
  int           _emulatorCyclesInRAM0;

  bool emulatorRunsFromRAM0() {
    return _alto.processor().onDeckTask() == Task::EMULATOR && _alto.processor().bank(Task::EMULATOR) == MicroInstructionBank::RAM0;
  }

public:
  TypedRun(AltoHardware& alto, KeySchedule& schedule, MouseHand& mouseHand, int cycles) :
    _alto(alto),
    _schedule(schedule),
    _mouseHand(mouseHand),
    _clock(),
    _progress(std::cout, _clock, cycles, CycleProgress::TEN_MILLION),
    _cycle(0),
    _emulatorCyclesInRAM0(0)
  {
  }

  int emulatorCyclesInRAM0() const {
    return _emulatorCyclesInRAM0;
  }

  void moveMouse(int dx, int dy) {
    _mouseHand.move(dx, dy);
  }

  int runUntilShown(const ScreenText& screen, const std::string& text, int step, int lastCycle) {
    while (!screen.shows(text) && _cycle < lastCycle) {
      runUntil(_cycle + step);
    }
    return _cycle;
  }

  void runUntil(int cycle) {
    for (; _cycle < cycle; _cycle++) {
      _schedule.playUntil(_cycle);
      _emulatorCyclesInRAM0 += emulatorRunsFromRAM0() ? 1 : 0;
      _alto.cycle();
      _mouseHand.elapse(1);
      _progress.cycled();
    }
    _schedule.playUntil(_cycle);
  }

};

static void clickRedThenHoldYellowAndMove(TypedRun& run, InputDevices& devices, int quit) {
  run.runUntil(quit + 37576000);
  devices.mouseButtonDown(MouseButton::RED);
  run.runUntil(quit + 38576000);
  devices.mouseButtonUp(MouseButton::RED);
  run.runUntil(quit + 42576000);
  devices.mouseButtonDown(MouseButton::YELLOW);
  run.runUntil(quit + 42926000);
  run.moveMouse(0, 20);
  run.runUntil(quit + 43576000);
  devices.mouseButtonUp(MouseButton::YELLOW);
}

static void clickRedOnTheClassCategories(TypedRun& run, InputDevices& devices, int quit) {
  run.runUntil(quit + 47536000);
  run.moveMouse(-15, 0);
  run.runUntil(quit + 48616000);
  run.moveMouse(0, 100);
  run.runUntil(quit + 50576000);
  devices.mouseButtonDown(MouseButton::RED);
  run.runUntil(quit + 51576000);
  devices.mouseButtonUp(MouseButton::RED);
}

static void clickRedOnNumbers(TypedRun& run, InputDevices& devices, int quit) {
  run.runUntil(quit + 72626000);
  run.moveMouse(0, 5);
  run.runUntil(quit + 73576000);
  devices.mouseButtonDown(MouseButton::RED);
  run.runUntil(quit + 74576000);
  devices.mouseButtonUp(MouseButton::RED);
}

TEST_CASE("Alto II boots Smalltalk-76 from xmsmall.dsk: at microcycle 60000000 the Executive shows its banner, \"Alto Executive/12\" in Gacha12, and \"resume xmsmall.boot\" and RETURN are typed from then, each key down 200000 microcycles and up 200000; by 200000000, looked for every frame of two fields, 196000 microcycles, from 60000000, as how long resuming takes depends on where the Alto OS posts its disk commands against the sector marks (hardware-audit fixes/on-stack/Q21-ST76.md), the screen shows, in Cream10, \"user quit\" and the emulator task has run Smalltalk-76's microcode from RAM0 (build/InterimTests/smalltalk-76.png); then, counting from that frame, the mouse moves 78 right and 18 up 22646000 microcycles later, from where Smalltalk-76 put it, 67 and 48, and clicks RED, held 1000000 microcycles, then YELLOW, moving 20 down with YELLOW held, each move turned within half a field that holds none of Smalltalk-76's 60 Hz write-backs of MOUSEX and MOUSEY, and MOUSEX and MOUSEY hold where the moves take it, 145 and 30 by 36576000 and 145 and 50 by 46576000 (build/InterimTests/smalltalk-76-mouse.png); then a RED click in the Classes window, held 1000000 microcycles, lists the class categories by 72576000, among them AllClasses, SystemOrganization, 'Kernel Classes' and 'Numbers' (build/InterimTests/smalltalk-76-class-categories.png), and a RED click on 'Numbers', held 1000000 microcycles, selects it and lists its classes by 97576000, among them Float, Integer, LargeInteger, MachineDouble and Natural (build/InterimTests/smalltalk-76-classes.png)" * doctest::skip(WITHOUT_XMSMALL) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const int            mouseMoveCycles  = 22646000;
  const unsigned short placedMouseX     = 67;
  const unsigned short placedMouseY     = 48;
  const int            mouseDX          = 78;
  const int            mouseDY          = -18;
  const int            movedCycles      = 36576000;
  const int            clickedCycles    = 46576000;
  const unsigned short movedMouseX      = 145;
  const unsigned short movedMouseY      = 30;
  const unsigned short clickedMouseY    = 50;
  const int            categoriesCycles = 72576000;
  const int            classesCycles    = 97576000;
  const unsigned short classesMouseX    = 130;
  const unsigned short categoriesMouseY = 150;
  const unsigned short classesMouseY    = 155;
  const ALFont         gacha12          = ALFontFile::read(AltoFonts::gacha12VeryThin());
  const ALFont         cream10          = ALFontFile::read(AltoFonts::cream10());
  const ROMFolderPROMs proms(AltoIIPROMs::dispatchFolder(), ALTO_II_XM.promFolder());
  DiskPackFile         pack(AltoIIDisks::path("xmsmall.dsk"));
  Alto                 alto(&proms, &ALTO_II_XM, &ONE_K_RAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE, OrbitBoard::NONE);
  InputDevices&        devices          = *alto.devices();
  const MainMemory&    mainMemory       = *alto.mainMemory();
  MouseHand            mouseHand(devices.mouse());
  KeySchedule          schedule(&devices, TYPING_CYCLE, KEY_DOWN_CYCLES, KEY_UP_CYCLES);
  TypedRun             run(*alto.machine(), schedule, mouseHand, QUIT_BOUND + classesCycles);
  const ScreenText     executive(alto.frameBuffer(), gacha12);
  const ScreenText     smalltalk(alto.frameBuffer(), cream10);
  alto.loadPack(DiskUnit::DP0, &pack);
  typeResumeXMSmallBoot(schedule);
  run.runUntil(TYPING_CYCLE);
  CHECK(executive.shows("Alto Executive/12"));
  const int quit = run.runUntilShown(smalltalk, "user quit", FRAME_CYCLES, QUIT_BOUND);
  const std::string png = InterimOutputs::path("smalltalk-76.png");
  FrameBufferPNGFile::write(png, alto.frameBuffer());
  MESSAGE("the Smalltalk-76 screen is in " << png);
  CHECK(run.emulatorCyclesInRAM0() > 0);
  CHECK(smalltalk.shows("user quit"));
  CHECK(std::filesystem::is_regular_file(png));
  run.runUntil(quit + mouseMoveCycles);
  CHECK(mainMemory.read(MOUSEX, Task::EMULATOR, false) == placedMouseX);
  CHECK(mainMemory.read(MOUSEY, Task::EMULATOR, false) == placedMouseY);
  run.moveMouse(mouseDX, mouseDY);
  run.runUntil(quit + movedCycles);
  CHECK(mainMemory.read(MOUSEX, Task::EMULATOR, false) == movedMouseX);
  CHECK(mainMemory.read(MOUSEY, Task::EMULATOR, false) == movedMouseY);
  clickRedThenHoldYellowAndMove(run, devices, quit);
  run.runUntil(quit + clickedCycles);
  const std::string mousePNG = InterimOutputs::path("smalltalk-76-mouse.png");
  FrameBufferPNGFile::write(mousePNG, alto.frameBuffer());
  MESSAGE("the Smalltalk-76 screen after the mouse moves is in " << mousePNG);
  CHECK(mainMemory.read(MOUSEX, Task::EMULATOR, false) == movedMouseX);
  CHECK(mainMemory.read(MOUSEY, Task::EMULATOR, false) == clickedMouseY);
  CHECK(std::filesystem::is_regular_file(mousePNG));
  clickRedOnTheClassCategories(run, devices, quit);
  run.runUntil(quit + categoriesCycles);
  const std::string categoriesPNG = InterimOutputs::path("smalltalk-76-class-categories.png");
  FrameBufferPNGFile::write(categoriesPNG, alto.frameBuffer());
  MESSAGE("the Smalltalk-76 class categories are in " << categoriesPNG);
  CHECK(smalltalk.shows("AllClasses"));
  CHECK(smalltalk.shows("SystemOrganization"));
  CHECK(smalltalk.shows("'Kernel Classes'"));
  CHECK(smalltalk.shows("'Numbers'"));
  CHECK(mainMemory.read(MOUSEX, Task::EMULATOR, false) == classesMouseX);
  CHECK(mainMemory.read(MOUSEY, Task::EMULATOR, false) == categoriesMouseY);
  CHECK(std::filesystem::is_regular_file(categoriesPNG));
  clickRedOnNumbers(run, devices, quit);
  run.runUntil(quit + classesCycles);
  const std::string classesPNG = InterimOutputs::path("smalltalk-76-classes.png");
  FrameBufferPNGFile::write(classesPNG, alto.frameBuffer());
  MESSAGE("the Smalltalk-76 classes of 'Numbers' are in " << classesPNG);
  CHECK(smalltalk.showsInverse("'Numbers'"));
  CHECK(smalltalk.shows("Float"));
  CHECK(smalltalk.shows("Integer"));
  CHECK(smalltalk.shows("LargeInteger"));
  CHECK(smalltalk.shows("MachineDouble"));
  CHECK(smalltalk.shows("Natural"));
  CHECK(mainMemory.read(MOUSEX, Task::EMULATOR, false) == classesMouseX);
  CHECK(mainMemory.read(MOUSEY, Task::EMULATOR, false) == classesMouseY);
  CHECK(std::filesystem::is_regular_file(classesPNG));
}

TEST_SUITE_END();
