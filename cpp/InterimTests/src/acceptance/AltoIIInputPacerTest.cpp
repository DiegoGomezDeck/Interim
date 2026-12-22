#include "doctest.h"

#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "disk/DiskUnit.hpp"
#include "display/FrameBuffer.hpp"
#include "fakes/OrbitBoard.hpp"
#include "fakes/TridentBoard.hpp"
#include "files/DiskPackFile.hpp"
#include "files/ROMFolderPROMs.hpp"
#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"
#include "input/InputPacer.hpp"
#include "input/MouseButton.hpp"
#include "memory/MainMemory.hpp"
#include "microcode/Task.hpp"
#include "system/Alto.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoIIXMSystem.hpp"
#include "timing/AltoTiming.hpp"


TEST_SUITE_BEGIN("acceptance");

static const AltoIIXMSystem       ALTO_II_XM;
static const OneKRAMConfiguration ONE_K_RAM;

static const bool           WITHOUT_XMSMALL  = !AltoIIPROMs::present() || !AltoIIDisks::present("xmsmall.dsk");
static const int            EXECUTIVE_CYCLE  = 60000000;
static const int            FIELD_CYCLES     = (int) AltoTiming::FIELD_CYCLES;
static const int            ANSWER_FRAMES    = 120;
static const int            ABOVE_PROMPT_TOP = 160;
static const int            ABOVE_PROMPT_END = 280;
static const int            MEMORY_WORDS     = 0200000;
static const int            KEYBOARD_WORDS   = 5;
static const unsigned short KBDAD            = 0177034;
static const unsigned short UTILIN           = 0177030;
static const int            STATE_TO_ADDRS   = 7;
static const int            UTILIN_STATE     = 4;
static const unsigned short RED_STATE        = 04;

static int blackPixelsAbovePrompt(const FrameBuffer& frame) {
  int black = 0;
  for (int y = ABOVE_PROMPT_TOP; y < ABOVE_PROMPT_END; y++) {
    for (int x = 0; x < FrameBuffer::WIDTH; x++) {
      black += frame.isBlack(x, y) ? 1 : 0;
    }
  }
  return black;
}

static bool holdsKeyboardAddresses(const MainMemory& memory, int address) {
  const unsigned short addresses[KEYBOARD_WORDS] = { KBDAD, KBDAD + 1, KBDAD + 2, KBDAD + 3, UTILIN };
  for (int word = 0; word < KEYBOARD_WORDS; word++) {
    if (memory.read(address + word, Task::EMULATOR, false) != addresses[word]) {
      return false;
    }
  }
  return true;
}

static int keyboardHandlerUTILINState(const MainMemory& memory) {
  for (int address = STATE_TO_ADDRS; address < MEMORY_WORDS - KEYBOARD_WORDS; address++) {
    if (holdsKeyboardAddresses(memory, address)) {
      return address - STATE_TO_ADDRS + UTILIN_STATE;
    }
  }
  return -1;
}

class PacedRun {
private:
  AltoHardware& _alto;
  InputPacer&   _pacer;

public:
  PacedRun(AltoHardware& alto, InputPacer& pacer) :
    _alto(alto),
    _pacer(pacer)
  {
  }

  void runFrame() {
    for (int cycle = 0; cycle < FIELD_CYCLES; cycle++) {
      _alto.cycle();
    }
    _pacer.elapse(FIELD_CYCLES);
  }

  void run(int cycles) {
    for (int cycle = 0; cycle < cycles; cycle++) {
      _alto.cycle();
    }
  }

};

TEST_CASE("Alto II booting xmsmall.dsk: the Alto OS keyboard handler takes a ? and a RED click whose presses and releases a host makes at one cycle, between two frames, through InputPacer: the Executive answers the ? and the handler's key state records RED down" * doctest::skip(WITHOUT_XMSMALL)) {
  const ROMFolderPROMs proms(AltoIIPROMs::dispatchFolder(), ALTO_II_XM.promFolder());
  DiskPackFile         pack(AltoIIDisks::path("xmsmall.dsk"));
  Alto                 alto(&proms, &ALTO_II_XM, &ONE_K_RAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE, OrbitBoard::NONE);
  const MainMemory&    mainMemory = *alto.mainMemory();
  InputPacer           pacer(alto.devices());
  PacedRun             paced(*alto.machine(), pacer);
  alto.loadPack(DiskUnit::DP0, &pack);
  paced.run(EXECUTIVE_CYCLE);
  const int utilinState = keyboardHandlerUTILINState(mainMemory);
  REQUIRE(utilinState >= 0);
  CHECK(blackPixelsAbovePrompt(alto.frameBuffer()) == 0);
  pacer.keyDown(AltoKey::SHIFT_LEFT);
  pacer.keyDown(AltoKey::SLASH);
  pacer.keyUp(AltoKey::SLASH);
  pacer.keyUp(AltoKey::SHIFT_LEFT);
  pacer.mouseButtonDown(MouseButton::RED);
  pacer.mouseButtonUp(MouseButton::RED);
  bool redDown = false;
  for (int frame = 0; frame < ANSWER_FRAMES; frame++) {
    paced.runFrame();
    redDown = redDown || (mainMemory.read(utilinState, Task::EMULATOR, false) & RED_STATE) != 0;
  }
  CHECK(blackPixelsAbovePrompt(alto.frameBuffer()) > 0);
  CHECK(redDown);
  CHECK((mainMemory.read(utilinState, Task::EMULATOR, false) & RED_STATE) == 0);
}

TEST_SUITE_END();
