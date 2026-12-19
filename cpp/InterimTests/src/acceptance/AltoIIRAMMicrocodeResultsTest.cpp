#include "doctest.h"

#include "acceptance/InterimOutputs.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIHashes.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/NewDispatchPROMFile.hpp"
#include "acceptance/SettledScreen.hpp"
#include "audio/AudioDAC.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/MicroInstructionROM.hpp"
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
#include "system/AltoII.hpp"

#include <iostream>
#include <iterator>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool WITHOUT_XMSMALL    = !AltoIIPROMs::present() || !AltoIIDisks::present("xmsmall.dsk");
static const bool WITHOUT_GAMES      = !AltoIIPROMs::present() || !AltoIIDisks::present("games.dsk");
static const int  FIELD_CYCLES       = 98039;
static const int  SETTLING_FIELDS    = 10;
static const int  SETTLED_FIELDS     = 8;
static const int  KEY_DOWN_CYCLES    = 200000;
static const int  KEY_UP_CYCLES      = 200000;
static const int  XMSMALL_TYPING     = 60000000;
static const int  GAMES_TYPING       = 80000000;
static const char CONTRALTO_2[]      = "ContrAlto 2";
static const char SALTO[]            = "SALTO";
static const int  MOUSEX             = 0424;
static const int  MOUSEY             = 0425;

struct OracleScreen {
  const char*  oracle;
  unsigned int frame;
};

struct OracleControlRAM {
  const char*  oracle;
  unsigned int controlRAM;
};

enum class MouseAction {
  MOVE,
  PRESS,
  RELEASE
};

struct MouseEvent {
  int         cycle;
  MouseAction action;
  int         dx;
  int         dy;
  MouseButton button;
};

class SettlingRun {
private:
  AltoII&           _alto;
  InputDevices&     _devices;
  KeySchedule&      _keys;
  const MouseEvent* _mouseEvents;
  const int         _mouseEventCount;
  SteadyClock       _clock;
  CycleProgress     _progress;
  SettledScreen     _screen;
  int               _cycle;
  int               _nextMouseEvent;

  void playMouseUntil(int cycle) {
    for (; _nextMouseEvent < _mouseEventCount && _mouseEvents[_nextMouseEvent].cycle <= cycle; _nextMouseEvent++) {
      const MouseEvent& event = _mouseEvents[_nextMouseEvent];
      if (event.action == MouseAction::MOVE) {
        _devices.mouseMoved(event.dx, event.dy);
      } else if (event.action == MouseAction::PRESS) {
        _devices.mouseButtonDown(event.button);
      } else {
        _devices.mouseButtonUp(event.button);
      }
    }
  }

public:
  SettlingRun(AltoII& alto, InputDevices& devices, KeySchedule& keys, const MouseEvent* mouseEvents, int mouseEventCount, int cycles) :
    _alto(alto),
    _devices(devices),
    _keys(keys),
    _mouseEvents(mouseEvents),
    _mouseEventCount(mouseEventCount),
    _clock(),
    _progress(std::cout, _clock, cycles, CycleProgress::TEN_MILLION),
    _screen(SETTLING_FIELDS, SETTLED_FIELDS),
    _cycle(0),
    _nextMouseEvent(0)
  {
  }

  void runUntil(int cycle) {
    for (; _cycle < cycle; _cycle++) {
      _keys.playUntil(_cycle);
      playMouseUntil(_cycle);
      if (_cycle % FIELD_CYCLES == 0) {
        _screen.sample(AltoIIHashes::frame(_alto.frameBuffer()));
      }
      _alto.cycle();
      _progress.cycled();
    }
  }

  void checkResult(const std::string& png, const OracleScreen* screens, int screenCount, const OracleControlRAM* controlRAMs, int controlRAMCount) {
    const std::string path = InterimOutputs::path(png);
    FrameBufferPNGFile::write(path, _alto.frameBuffer());
    MESSAGE("the screen at microcycle " << _cycle << " is in " << path);
    CHECK(_screen.hasSettled());
    for (int screen = 0; screen < screenCount; screen++) {
      INFO("oracle: " << std::string(screens[screen].oracle));
      CHECK(_screen.frame() == screens[screen].frame);
    }
    for (int controlRAM = 0; controlRAM < controlRAMCount; controlRAM++) {
      INFO("oracle: " << std::string(controlRAMs[controlRAM].oracle));
      CHECK(AltoIIHashes::controlRAM(_alto.processor().controlRAM()) == controlRAMs[controlRAM].controlRAM);
    }
  }

};

static void type(KeySchedule& schedule, const AltoKey* keys, int keyCount) {
  for (int key = 0; key < keyCount; key++) {
    schedule.type(keys[key]);
  }
}

static const AltoKey RESUME_XMSMALL_BOOT[] = { AltoKey::R, AltoKey::E, AltoKey::S, AltoKey::U, AltoKey::M, AltoKey::E,
                                               AltoKey::SPACE, AltoKey::X, AltoKey::M, AltoKey::S, AltoKey::M, AltoKey::A,
                                               AltoKey::L, AltoKey::L, AltoKey::PERIOD, AltoKey::B, AltoKey::O, AltoKey::O,
                                               AltoKey::T, AltoKey::RETURN };

static const MouseEvent SMALLTALK_76_MOUSE[] = {
  { 150000000, MouseAction::MOVE, 78, -18, MouseButton::RED },  { 165000000, MouseAction::PRESS, 0, 0, MouseButton::RED },
  { 166000000, MouseAction::RELEASE, 0, 0, MouseButton::RED },  { 170000000, MouseAction::PRESS, 0, 0, MouseButton::YELLOW },
  { 170300000, MouseAction::MOVE, 0, 20, MouseButton::RED },    { 171000000, MouseAction::RELEASE, 0, 0, MouseButton::YELLOW },
  { 175000000, MouseAction::MOVE, -15, 0, MouseButton::RED },   { 176000000, MouseAction::MOVE, 0, 100, MouseButton::RED },
  { 178000000, MouseAction::PRESS, 0, 0, MouseButton::RED },    { 179000000, MouseAction::RELEASE, 0, 0, MouseButton::RED },
  { 200000000, MouseAction::MOVE, 0, 5, MouseButton::RED },     { 201000000, MouseAction::PRESS, 0, 0, MouseButton::RED },
  { 202000000, MouseAction::RELEASE, 0, 0, MouseButton::RED }
};

static const AltoKey NAKED_LADY[] = { AltoKey::N, AltoKey::A, AltoKey::K, AltoKey::E, AltoKey::D, AltoKey::L, AltoKey::A,
                                      AltoKey::D, AltoKey::Y, AltoKey::RETURN };

static const AltoKey PACMAN7[] = { AltoKey::P, AltoKey::A, AltoKey::C, AltoKey::M, AltoKey::A, AltoKey::N, AltoKey::DIGIT_7,
                                   AltoKey::RETURN };

static const OracleScreen     SMALLTALK_76_BOOTED[]      = { { CONTRALTO_2, 0xC5F1B996u } };
static const OracleScreen     SMALLTALK_76_MOVED[]       = { { CONTRALTO_2, 0x80EC6EF3u } };
static const OracleScreen     SMALLTALK_76_CLICKED[]     = { { CONTRALTO_2, 0xB2E4EF13u } };
static const OracleScreen     SMALLTALK_76_CATEGORIES[]  = { { CONTRALTO_2, 0x0528310Cu } };
static const OracleScreen     SMALLTALK_76_CLASSES[]     = { { CONTRALTO_2, 0x9AD4ABD5u } };
static const OracleControlRAM SMALLTALK_76_CONTROL_RAM[] = { { CONTRALTO_2, 0xDE6DC400u }, { SALTO, 0xDE6DC400u } };
static const OracleScreen     NAKED_LADY_RUNNING[]       = { { CONTRALTO_2, 0x5951ECEFu } };
static const OracleControlRAM NAKED_LADY_CONTROL_RAM[]   = { { CONTRALTO_2, 0x785FB14Fu }, { SALTO, 0x785FB14Fu } };
static const OracleScreen     PACMAN7_LOADED[]           = { { CONTRALTO_2, 0x5951ECEFu } };
static const OracleControlRAM PACMAN7_CONTROL_RAM[]      = { { CONTRALTO_2, 0x2DB27204u }, { SALTO, 0x2DB27204u } };

TEST_CASE("Alto II runs Smalltalk-76 from xmsmall.dsk, whose emulator microcode the Alto loads into the control RAM with WRTRAM, to the same results as ContrAlto 2, whatever the cycles they take: with \"resume xmsmall.boot\" typed from microcycle 60000000 and the mouse moves and clicks of the cycle-exact test, the screen at 140000000, 165000000, 173000000, 196000000 and 215000000 microcycles has settled, 8 of the 10 fields before showing it, and equals the screen ContrAlto 2 rests on there, the control RAM equals ContrAlto 2's and SALTO's, whose screens are not compared as it XORs a cursor that changes from field to field, and so do the mouse coordinates MOUSEX and MOUSEY (build/InterimTests/smalltalk-76-result-*.png)" * doctest::skip(WITHOUT_XMSMALL)) {
  const int                 categoriesCycle  = 196000000;
  const int                 classesCycle     = 215000000;
  const unsigned short      movedMouseX      = 145;
  const unsigned short      movedMouseY      = 30;
  const unsigned short      clickedMouseY    = 50;
  const unsigned short      classesMouseX    = 130;
  const unsigned short      categoriesMouseY = 150;
  const unsigned short      classesMouseY    = 155;
  const PROMImageFiles      proms(AltoIIPROMs::folder());
  const MicroInstructionROM rom(&proms);
  const ConstantROM         constants(&proms);
  const NewDispatchPROMFile dispatch;
  DiskPackFile              pack(AltoIIDisks::path("xmsmall.dsk"));
  InputDevices              devices;
  AudioDAC                  dac(&devices);
  XMMainMemory              mainMemory(&dac);
  AltoII                    alto(&rom, &constants, &mainMemory, AltoII::DEFAULT_HOST_ADDRESS);
  KeySchedule               keys(&devices, XMSMALL_TYPING, KEY_DOWN_CYCLES, KEY_UP_CYCLES);
  SettlingRun               run(alto, devices, keys, SMALLTALK_76_MOUSE, std::size(SMALLTALK_76_MOUSE), classesCycle);
  alto.configureDispatchPROM(dispatch.prom());
  alto.loadPack(DiskUnit::DP0, &pack);
  alto.connectMouse(devices.mouse());
  type(keys, RESUME_XMSMALL_BOOT, std::size(RESUME_XMSMALL_BOOT));
  run.runUntil(140000000);
  run.checkResult("smalltalk-76-result-booted.png", SMALLTALK_76_BOOTED, std::size(SMALLTALK_76_BOOTED), SMALLTALK_76_CONTROL_RAM, std::size(SMALLTALK_76_CONTROL_RAM));
  run.runUntil(165000000);
  run.checkResult("smalltalk-76-result-moved.png", SMALLTALK_76_MOVED, std::size(SMALLTALK_76_MOVED), SMALLTALK_76_CONTROL_RAM, std::size(SMALLTALK_76_CONTROL_RAM));
  CHECK(mainMemory.read(MOUSEX) == movedMouseX);
  CHECK(mainMemory.read(MOUSEY) == movedMouseY);
  run.runUntil(173000000);
  run.checkResult("smalltalk-76-result-clicked.png", SMALLTALK_76_CLICKED, std::size(SMALLTALK_76_CLICKED), SMALLTALK_76_CONTROL_RAM, std::size(SMALLTALK_76_CONTROL_RAM));
  CHECK(mainMemory.read(MOUSEX) == movedMouseX);
  CHECK(mainMemory.read(MOUSEY) == clickedMouseY);
  run.runUntil(categoriesCycle);
  run.checkResult("smalltalk-76-result-class-categories.png", SMALLTALK_76_CATEGORIES, std::size(SMALLTALK_76_CATEGORIES), SMALLTALK_76_CONTROL_RAM, std::size(SMALLTALK_76_CONTROL_RAM));
  CHECK(mainMemory.read(MOUSEX) == classesMouseX);
  CHECK(mainMemory.read(MOUSEY) == categoriesMouseY);
  run.runUntil(classesCycle);
  run.checkResult("smalltalk-76-result-classes.png", SMALLTALK_76_CLASSES, std::size(SMALLTALK_76_CLASSES), SMALLTALK_76_CONTROL_RAM, std::size(SMALLTALK_76_CONTROL_RAM));
  CHECK(mainMemory.read(MOUSEX) == classesMouseX);
  CHECK(mainMemory.read(MOUSEY) == classesMouseY);
}

TEST_CASE("Alto II runs NakedLady from games.dsk, which loads its microcode into the control RAM with WRTRAM and boots into it with STARTF, to the same result as ContrAlto 2, whatever the cycles it takes: with \"NakedLady\" and RETURN typed from microcycle 80000000, the screen at 99000000 has settled, 8 of the 10 fields before showing it, and equals ContrAlto 2's, and the control RAM equals ContrAlto 2's and SALTO's, whose screens are not compared as it XORs a cursor that changes from field to field (build/InterimTests/nakedlady-result.png)" * doctest::skip(WITHOUT_GAMES)) {
  const int                 cycles = 99000000;
  const PROMImageFiles      proms(AltoIIPROMs::folder());
  const MicroInstructionROM rom(&proms);
  const ConstantROM         constants(&proms);
  const NewDispatchPROMFile dispatch;
  DiskPackFile              pack(AltoIIDisks::path("games.dsk"));
  InputDevices              devices;
  AudioDAC                  dac(&devices);
  XMMainMemory              mainMemory(&dac);
  AltoII                    alto(&rom, &constants, &mainMemory, AltoII::DEFAULT_HOST_ADDRESS);
  KeySchedule               keys(&devices, GAMES_TYPING, KEY_DOWN_CYCLES, KEY_UP_CYCLES);
  SettlingRun               run(alto, devices, keys, nullptr, 0, cycles);
  alto.configureDispatchPROM(dispatch.prom());
  alto.loadPack(DiskUnit::DP0, &pack);
  alto.connectMouse(devices.mouse());
  type(keys, NAKED_LADY, std::size(NAKED_LADY));
  run.runUntil(cycles);
  run.checkResult("nakedlady-result.png", NAKED_LADY_RUNNING, std::size(NAKED_LADY_RUNNING), NAKED_LADY_CONTROL_RAM, std::size(NAKED_LADY_CONTROL_RAM));
}

TEST_CASE("Alto II runs Pac-Man (pacman7 on games.dsk), which loads its microcode into the control RAM with WRTRAM, to the same result as ContrAlto 2, whatever the cycles it takes: with \"pacman7\" and RETURN typed from microcycle 80000000, the screen at 100000000, cleared after the control RAM is loaded, has settled, 8 of the 10 fields before showing it, and equals ContrAlto 2's, and the control RAM equals ContrAlto 2's and SALTO's, whose screens are not compared as it XORs a cursor that changes from field to field (build/InterimTests/pacman7-result.png); its \"SKILL LEVEL?\" screen, from 107800000, keeps changing with a field of 98000 microcycles, in ContrAlto 2 too, so it does not settle" * doctest::skip(WITHOUT_GAMES)) {
  const int                 cycles = 100000000;
  const PROMImageFiles      proms(AltoIIPROMs::folder());
  const MicroInstructionROM rom(&proms);
  const ConstantROM         constants(&proms);
  const NewDispatchPROMFile dispatch;
  DiskPackFile              pack(AltoIIDisks::path("games.dsk"));
  InputDevices              devices;
  AudioDAC                  dac(&devices);
  XMMainMemory              mainMemory(&dac);
  AltoII                    alto(&rom, &constants, &mainMemory, AltoII::DEFAULT_HOST_ADDRESS);
  KeySchedule               keys(&devices, GAMES_TYPING, KEY_DOWN_CYCLES, KEY_UP_CYCLES);
  SettlingRun               run(alto, devices, keys, nullptr, 0, cycles);
  alto.configureDispatchPROM(dispatch.prom());
  alto.loadPack(DiskUnit::DP0, &pack);
  alto.connectMouse(devices.mouse());
  type(keys, PACMAN7, std::size(PACMAN7));
  run.runUntil(cycles);
  run.checkResult("pacman7-result.png", PACMAN7_LOADED, std::size(PACMAN7_LOADED), PACMAN7_CONTROL_RAM, std::size(PACMAN7_CONTROL_RAM));
}

TEST_SUITE_END();
