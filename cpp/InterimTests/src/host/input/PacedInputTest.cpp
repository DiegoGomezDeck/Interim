#include "doctest.h"

#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"
#include "input/InputPacer.hpp"
#include "input/Keyboard.hpp"
#include "input/PacedInput.hpp"

#include <vector>


static const int KBDAD = 0177034;
static const int HOLD  = (int) InputPacer::HOLD_CYCLES;

static std::vector<unsigned short> keyboardOf(const InputDevices& devices) {
  std::vector<unsigned short> words;
  for (int word = 0; word < Keyboard::WORDS; word++) {
    words.push_back(devices.read(KBDAD + word));
  }
  return words;
}

TEST_CASE("PacedInput passes the host's keys to the InputDevices through its InputPacer, one change held two fields") {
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

TEST_CASE("PacedInput types pasted text from the next elapse, one change each two fields: SHIFT_RIGHT, then H, for the H of Hi") {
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
