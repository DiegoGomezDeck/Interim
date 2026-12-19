#include "doctest.h"

#include "acceptance/InterimOutputs.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIHashes.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/NewDispatchPROMFile.hpp"
#include "acceptance/PackFileWords.hpp"
#include "acceptance/SettledScreen.hpp"
#include "acceptance/WrittenMicrocode.hpp"
#include "audio/AudioDAC.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/MicroInstructionBank.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "cpu/Task.hpp"
#include "disk/DiskUnit.hpp"
#include "display/FrameBuffer.hpp"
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

#include <algorithm>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const bool WITHOUT_GAMES      = !AltoIIPROMs::present() || !AltoIIDisks::present("games.dsk");
static const int  FIELD_CYCLES       = 98039;
static const int  SETTLING_FIELDS    = 10;
static const int  SETTLED_FIELDS     = 8;
static const int  KEY_DOWN_CYCLES    = 200000;
static const int  KEY_UP_CYCLES      = 200000;
static const int  GAMES_TYPING       = 80000000;
static const char CONTRALTO_2[]      = "ContrAlto 2";
static const char SALTO[]            = "SALTO";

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

class RAMMicrocodeRun {
private:
  AltoII&       _alto;
  KeySchedule&  _keys;
  SteadyClock   _clock;
  CycleProgress _progress;
  int           _cycle;
  int           _emulatorCyclesInRAM0;

  bool emulatorRunsFromRAM0() const {
    return _alto.processor().onDeckTask() == Task::EMULATOR && _alto.processor().bank(Task::EMULATOR) == MicroInstructionBank::RAM0;
  }

public:
  RAMMicrocodeRun(AltoII& alto, KeySchedule& keys, int cycles) :
    _alto(alto),
    _keys(keys),
    _clock(),
    _progress(std::cout, _clock, cycles, CycleProgress::TEN_MILLION),
    _cycle(0),
    _emulatorCyclesInRAM0(0)
  {
  }

  void runUntil(int cycle) {
    for (; _cycle < cycle; _cycle++) {
      _keys.playUntil(_cycle);
      _emulatorCyclesInRAM0 += emulatorRunsFromRAM0() ? 1 : 0;
      _alto.cycle();
      _progress.cycled();
    }
  }

  int emulatorCyclesInRAM0() const {
    return _emulatorCyclesInRAM0;
  }

  void writeScreen(const std::string& png) const {
    const std::string path = InterimOutputs::path(png);
    FrameBufferPNGFile::write(path, _alto.frameBuffer());
    MESSAGE("the screen at microcycle " << _cycle << " is in " << path);
  }

};

static bool carries(const std::vector<unsigned short>& file, const std::vector<unsigned short>& microcode) {
  return std::search(file.begin(), file.end(), microcode.begin(), microcode.end()) != file.end();
}

static int blackPixels(const FrameBuffer& frame) {
  int black = 0;
  for (int y = 0; y < FrameBuffer::HEIGHT; y++) {
    for (int x = 0; x < FrameBuffer::WIDTH; x++) {
      black += frame.isBlack(x, y) ? 1 : 0;
    }
  }
  return black;
}

static void type(KeySchedule& schedule, const AltoKey* keys, int keyCount) {
  for (int key = 0; key < keyCount; key++) {
    schedule.type(keys[key]);
  }
}

static const AltoKey NAKED_LADY[] = { AltoKey::N, AltoKey::A, AltoKey::K, AltoKey::E, AltoKey::D, AltoKey::L, AltoKey::A,
                                      AltoKey::D, AltoKey::Y, AltoKey::RETURN };

static const AltoKey PACMAN7[] = { AltoKey::P, AltoKey::A, AltoKey::C, AltoKey::M, AltoKey::A, AltoKey::N, AltoKey::DIGIT_7,
                                   AltoKey::RETURN };

static const OracleScreen     PACMAN7_LOADED[]           = { { CONTRALTO_2, 0x5951ECEFu } };
static const OracleControlRAM PACMAN7_CONTROL_RAM[]      = { { CONTRALTO_2, 0x2DB27204u }, { SALTO, 0x2DB27204u } };

TEST_CASE("Alto II runs NakedLady from games.dsk, which loads its microcode into the control RAM with WRTRAM and boots into it with STARTF: with \"NakedLady\" and RETURN typed from microcycle 80000000, by 99000000 the control RAM holds, word for word, the 1024 microinstructions NakedLady.run carries, the emulator task has run from RAM0, and the screen shows nothing but the 16x16 arrow cursor, 51 black pixels (build/InterimTests/nakedlady-result.png)" * doctest::skip(WITHOUT_GAMES)) {
  const int                 cycles       = 99000000;
  const int                 cursorPixels = 51;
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
  RAMMicrocodeRun           run(alto, keys, cycles);
  alto.configureDispatchPROM(dispatch.prom());
  alto.loadPack(DiskUnit::DP0, &pack);
  alto.connectMouse(devices.mouse());
  type(keys, NAKED_LADY, std::size(NAKED_LADY));
  run.runUntil(cycles);
  run.writeScreen("nakedlady-result.png");
  CHECK(carries(PackFileWords::of(pack, "NakedLady.run"), WrittenMicrocode::halfwords(alto.processor().controlRAM())));
  CHECK(run.emulatorCyclesInRAM0() > 0);
  CHECK(blackPixels(alto.frameBuffer()) == cursorPixels);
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
