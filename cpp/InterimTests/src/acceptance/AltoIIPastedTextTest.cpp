#include "doctest.h"

#include "acceptance/InterimOutputs.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/NewDispatchPROMFile.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "disk/DiskUnit.hpp"
#include "display/FrameBuffer.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"
#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"
#include "input/InputPacer.hpp"
#include "input/PastedText.hpp"
#include "memory/XMMainMemory.hpp"
#include "platform/FrameBufferPNGFile.hpp"
#include "system/AltoII.hpp"
#include "system/AltoIIXMSystemType.hpp"
#include "timing/AltoTiming.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

static const AltoIIXMSystemType   ALTO_II_XM;
static const OneKRAMConfiguration ONE_K_RAM;

static const bool        WITHOUT_XMSMALL   = !AltoIIPROMs::present() || !AltoIIDisks::present("xmsmall.dsk");
static const int         EXECUTIVE_CYCLE   = 60000000;
static const int         FIELD_CYCLES      = (int) AltoTiming::FIELD_CYCLES;
static const int         TYPIST_HOLD       = 3 * FIELD_CYCLES;
static const int         TYPED_CYCLE       = 100000000;
static const int         BELOW_BANNER      = 110;
static const int         LAST_PROMPT_TOP   = 296;
static const char* const PASTED            = "Hello, Alto! (A+B)=4 \"Q\" {~|} <$%&>\r";

class CountedRun {
private:
  AltoII&   _alto;
  long long _cycles;

public:
  explicit CountedRun(AltoII& alto) :
    _alto(alto),
    _cycles(0)
  {
  }

  long long cycles() const {
    return _cycles;
  }

  void run(int cycles) {
    for (int cycle = 0; cycle < cycles; cycle++) {
      _alto.cycle();
    }
    _cycles += cycles;
  }

  void runTo(long long cycle) {
    while (_cycles < cycle) {
      run(1);
    }
  }

};

class Typist {
private:
  CountedRun&   _run;
  InputDevices& _devices;

  void hold() {
    _run.run(TYPIST_HOLD);
  }

  void press(AltoKey key) {
    _devices.keyDown(key);
    hold();
  }

  void release(AltoKey key) {
    _devices.keyUp(key);
    hold();
  }

public:
  Typist(CountedRun& run, InputDevices& devices) :
    _run(run),
    _devices(devices)
  {
  }

  Typist& type(AltoKey key) {
    press(key);
    release(key);
    return *this;
  }

  Typist& typeShifted(AltoKey key) {
    press(AltoKey::SHIFT_LEFT);
    type(key);
    release(AltoKey::SHIFT_LEFT);
    return *this;
  }

};

class PastingHost {
private:
  CountedRun& _run;
  InputPacer& _pacer;
  PastedText& _text;

public:
  PastingHost(CountedRun& run, InputPacer& pacer, PastedText& text) :
    _run(run),
    _pacer(pacer),
    _text(text)
  {
  }

  void paste(const std::string& characters) {
    for (const char character : characters) {
      _text.add((unsigned char) character);
    }
  }

  void runFrame() {
    _run.run(FIELD_CYCLES);
    _pacer.elapse(FIELD_CYCLES);
    _text.typeOn(&_pacer);
  }

};

static int blackPixels(const FrameBuffer& frame, int top) {
  int black = 0;
  for (int y = top; y < FrameBuffer::HEIGHT; y++) {
    for (int x = 0; x < FrameBuffer::WIDTH; x++) {
      black += frame.isBlack(x, y) ? 1 : 0;
    }
  }
  return black;
}

static int differingPixels(const FrameBuffer& frame, const FrameBuffer& expected, int top, int bottom) {
  int differing = 0;
  for (int y = top; y < bottom; y++) {
    for (int x = 0; x < FrameBuffer::WIDTH; x++) {
      differing += frame.isBlack(x, y) != expected.isBlack(x, y) ? 1 : 0;
    }
  }
  return differing;
}

TEST_CASE("Alto II booting xmsmall.dsk: a line pasted at the Executive through PastedText and InputPacer, with upper case, shifted symbols and a RETURN, shows the lines a typist pressing each key 50 ms with the other shift key shows, the typed line and the Executive's answer (the last prompt line holds the blinking caret); written to build/InterimTests/pasted.png" * doctest::skip(WITHOUT_XMSMALL)) {
  const PROMImageFiles      proms(AltoIIPROMs::folder());
  const MicroInstructionROM rom(&proms);
  const ConstantROM         constants(&proms);
  const NewDispatchPROMFile dispatch;
  DiskPackFile              typedPack(AltoIIDisks::path("xmsmall.dsk"));
  DiskPackFile              pastedPack(AltoIIDisks::path("xmsmall.dsk"));
  InputDevices              typedDevices;
  InputDevices              pastedDevices;
  InputPacer                pacer(&pastedDevices);
  PastedText                text;
  XMMainMemory              typedMemory(&typedDevices);
  XMMainMemory              pastedMemory(&pastedDevices);
  AltoII                    typed(&rom, &constants, &typedMemory, &ALTO_II_XM, &ONE_K_RAM, AltoII::DEFAULT_HOST_ADDRESS);
  AltoII                    pasted(&rom, &constants, &pastedMemory, &ALTO_II_XM, &ONE_K_RAM, AltoII::DEFAULT_HOST_ADDRESS);
  CountedRun                typedRun(typed);
  CountedRun                pastedRun(pasted);
  Typist                    typist(typedRun, typedDevices);
  PastingHost               host(pastedRun, pacer, text);
  typed.configureDispatchPROM(dispatch.prom());
  pasted.configureDispatchPROM(dispatch.prom());
  typed.loadPack(DiskUnit::DP0, &typedPack);
  pasted.loadPack(DiskUnit::DP0, &pastedPack);
  typed.connectMouse(typedDevices.mouse());
  pasted.connectMouse(pastedDevices.mouse());
  typedRun.runTo(EXECUTIVE_CYCLE);
  typist.typeShifted(AltoKey::H).type(AltoKey::E).type(AltoKey::L).type(AltoKey::L).type(AltoKey::O).type(AltoKey::COMMA)
        .type(AltoKey::SPACE).typeShifted(AltoKey::A).type(AltoKey::L).type(AltoKey::T).type(AltoKey::O)
        .typeShifted(AltoKey::DIGIT_1).type(AltoKey::SPACE).typeShifted(AltoKey::DIGIT_9).typeShifted(AltoKey::A)
        .typeShifted(AltoKey::PLUS).typeShifted(AltoKey::B).typeShifted(AltoKey::DIGIT_0).type(AltoKey::PLUS)
        .type(AltoKey::DIGIT_4).type(AltoKey::SPACE).typeShifted(AltoKey::QUOTE).typeShifted(AltoKey::Q)
        .typeShifted(AltoKey::QUOTE).type(AltoKey::SPACE).typeShifted(AltoKey::LEFT_BRACKET).typeShifted(AltoKey::DIGIT_6)
        .typeShifted(AltoKey::BACKSLASH).typeShifted(AltoKey::RIGHT_BRACKET).type(AltoKey::SPACE).typeShifted(AltoKey::COMMA)
        .typeShifted(AltoKey::DIGIT_4).typeShifted(AltoKey::DIGIT_5).typeShifted(AltoKey::DIGIT_7)
        .typeShifted(AltoKey::PERIOD).type(AltoKey::RETURN);
  REQUIRE(typedRun.cycles() < TYPED_CYCLE);
  typedRun.runTo(TYPED_CYCLE);
  pastedRun.runTo(EXECUTIVE_CYCLE);
  const int executiveBlack = blackPixels(pasted.frameBuffer(), BELOW_BANNER);
  host.paste(PASTED);
  while (pastedRun.cycles() < TYPED_CYCLE) {
    host.runFrame();
  }
  CHECK(text.isEmpty());
  CHECK_FALSE(pacer.hasWaitingChanges());
  FrameBufferPNGFile::write(InterimOutputs::path("pasted.png"), pasted.frameBuffer());
  CHECK(blackPixels(pasted.frameBuffer(), BELOW_BANNER) > executiveBlack);
  CHECK(differingPixels(pasted.frameBuffer(), typed.frameBuffer(), BELOW_BANNER, LAST_PROMPT_TOP) == 0);
}

TEST_SUITE_END();
