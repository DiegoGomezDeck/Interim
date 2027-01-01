#include "doctest.h"

#include "fakes/AltoHardwareRig.hpp"
#include "fakes/NOPMicroInstructionMemoryFake.hpp"
#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"
#include "input/InputPacer.hpp"
#include "input/KeySettling.hpp"
#include "input/Keyboard.hpp"
#include "input/PacedInput.hpp"
#include "snapshot/SnapshotCopy.hpp"
#include "system/AltoHardware.hpp"

#include <vector>


static const int KBDAD = 0177034;
static const int HOLD  = (int) KeySettling::SETTLED_CYCLES;

static std::vector<unsigned short> keyboardOf(const InputDevices& devices) {
  std::vector<unsigned short> words;
  for (int word = 0; word < Keyboard::WORDS; word++) {
    words.push_back(devices.read(KBDAD + word));
  }
  return words;
}

TEST_CASE("PacedInput passes the host's keys to the InputDevices through its InputPacer, a press held six fields") {
  InputDevices devices;
  PacedInput   input(&devices);
  InputDevices expected;
  input.pacer()->keyDown(AltoKey::A);
  input.pacer()->keyUp(AltoKey::A);
  expected.keyDown(AltoKey::A);
  CHECK(keyboardOf(devices) == keyboardOf(expected));
  input.elapse(HOLD);
  expected.keyUp(AltoKey::A);
  CHECK(keyboardOf(devices) == keyboardOf(expected));
}

TEST_CASE("PacedInput types pasted text from the next elapse, one change each six fields when one is SHIFT: SHIFT_RIGHT, then H, for the H of Hi") {
  InputDevices devices;
  PacedInput   input(&devices);
  InputDevices expected;
  input.paste("Hi");
  CHECK(keyboardOf(devices) == keyboardOf(expected));
  input.elapse(HOLD);
  expected.keyDown(AltoKey::SHIFT_RIGHT);
  CHECK(keyboardOf(devices) == keyboardOf(expected));
  input.elapse(HOLD);
  expected.keyDown(AltoKey::H);
  CHECK(keyboardOf(devices) == keyboardOf(expected));
}

TEST_CASE("PacedInput takes the pasted text as bytes, so a character past 127 is not a negative one: it is skipped, as PastedText skips what it cannot type") {
  InputDevices devices;
  PacedInput   input(&devices);
  InputDevices expected;
  input.paste("\xE9");
  input.elapse(HOLD);
  CHECK(keyboardOf(devices) == keyboardOf(expected));
}

TEST_CASE("PacedInput hands a host's mouse motion to its MouseHand, which turns the InputDevices' AIMMouse count by count: (3, -2) reads 3 X counts right and 2 Y counts up within half a field") {
  const int    mrtWakeupCycles = 224;
  const int    halfFieldReads  = 219;
  const int    xPlus           = 6;
  const int    yMinus          = 1;
  InputDevices devices;
  PacedInput   input(&devices);
  int          xCounts = 0;
  int          yCounts = 0;
  input.mouseMoved(3, -2);
  for (int read = 0; read < halfFieldReads; read++) {
    input.mouseHand()->elapse(mrtWakeupCycles);
    const int code = devices.mouse()->readMouse();
    xCounts += code == xPlus ? 1 : 0;
    yCounts += code == yMinus ? 1 : 0;
  }
  CHECK(xCounts == 3);
  CHECK(yCounts == 2);
  CHECK_FALSE(input.mouseHand()->isMoving());
}

TEST_CASE("PacedInput is at rest with no text to type, no change of a key waiting or held and its MouseHand at rest") {
  InputDevices devices;
  PacedInput   input(&devices);
  CHECK(input.isAtRest());
  input.pacer()->keyDown(AltoKey::A);
  input.pacer()->keyUp(AltoKey::A);
  CHECK_FALSE(input.isAtRest());
  input.elapse(HOLD);
  input.elapse(HOLD);
  CHECK(input.isAtRest());
  input.paste("a");
  CHECK_FALSE(input.isAtRest());
  input.elapse(HOLD);
  input.elapse(HOLD);
  input.elapse(HOLD);
  CHECK(input.isAtRest());
  input.mouseMoved(1, 0);
  CHECK_FALSE(input.isAtRest());
}

TEST_CASE("PacedInput, run at rest, takes the next key, count of the mouse and pasted text, from a pacer and a hand its host kept too") {
  const NOPMicroInstructionMemoryFake microcode;
  AltoHardwareRig                     rig(&microcode);
  AltoHardware                        machine = rig.alto();
  InputDevices                        devices;
  PacedInput                          input(&devices);
  InputPacer* const                   pacer = input.pacer();
  MouseHand* const                    hand  = input.mouseHand();
  InputDevices                        released;
  InputDevices                        pressed;
  pressed.keyDown(AltoKey::A);
  input.run(&machine, 1);
  pacer->keyDown(AltoKey::A);
  pacer->keyUp(AltoKey::A);
  CHECK(keyboardOf(devices) == keyboardOf(pressed));
  input.run(&machine, HOLD);
  CHECK(keyboardOf(devices) == keyboardOf(released));
  input.run(&machine, HOLD);
  REQUIRE(input.isAtRest());
  input.run(&machine, 1);
  hand->move(1, 0);
  input.run(&machine, HOLD);
  CHECK_FALSE(hand->isMoving());
  REQUIRE(input.isAtRest());
  input.run(&machine, 1);
  input.paste("a");
  input.run(&machine, HOLD);
  CHECK(keyboardOf(devices) == keyboardOf(pressed));
}

TEST_CASE("PacedInput, run at rest, goes on with the change that the snapshot it is restored from was holding") {
  const NOPMicroInstructionMemoryFake microcode;
  AltoHardwareRig                     rig(&microcode);
  AltoHardware                        machine = rig.alto();
  InputDevices                        savedDevices;
  PacedInput                          saved(&savedDevices);
  InputDevices                        devices;
  PacedInput                          restored(&devices);
  saved.pacer()->keyDown(AltoKey::A);
  saved.pacer()->keyUp(AltoKey::A);
  restored.run(&machine, 1);
  SnapshotCopy::copy(saved, &restored);
  restored.run(&machine, HOLD);
  restored.run(&machine, HOLD);
  CHECK(restored.isAtRest());
}

TEST_CASE("PacedInput holds down the keys of a boot from the first microcycle, all at once, and is not at rest until the Alto has read them and they are let go") {
  InputDevices devices;
  PacedInput   input(&devices);
  InputDevices idle;
  InputDevices expected;
  CHECK(input.isAtRest());
  input.holdToBoot({ AltoKey::BS, AltoKey::QUOTE });
  expected.keyDown(AltoKey::BS);
  expected.keyDown(AltoKey::QUOTE);
  CHECK_FALSE(input.isAtRest());
  input.elapse(HOLD);
  CHECK_FALSE(input.isAtRest());
  CHECK(keyboardOf(devices) == keyboardOf(expected));
  input.elapse(1);
  CHECK(input.isAtRest());
  CHECK(keyboardOf(devices) == keyboardOf(idle));
}

TEST_CASE("PacedInput goes on holding the keys of a boot when the host releases all its keys, as it does when the page loses the keyboard") {
  InputDevices devices;
  PacedInput   input(&devices);
  InputDevices expected;
  input.holdToBoot({ AltoKey::BS });
  expected.keyDown(AltoKey::BS);
  input.pacer()->releaseAll();
  input.elapse(HOLD);
  CHECK(keyboardOf(devices) == keyboardOf(expected));
}

TEST_CASE("PacedInput at rest lets go of the keys of a boot too, once the Alto it runs has read them") {
  const NOPMicroInstructionMemoryFake microcode;
  InputDevices                        devices;
  PacedInput                          input(&devices);
  InputDevices                        idle;
  AltoHardwareRig                     rig(&microcode);
  AltoHardware                        machine = rig.alto();
  input.run(&machine, 1);
  input.holdToBoot({ AltoKey::BS });
  keyboardOf(devices);
  input.run(&machine, 1);
  CHECK(keyboardOf(devices) == keyboardOf(idle));
}
