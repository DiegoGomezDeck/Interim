#include "doctest.h"

#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"
#include "input/InputPacer.hpp"
#include "input/KeysetKey.hpp"
#include "input/MouseButton.hpp"


static const int  UTILIN      = 0177030;
static const int  WORDS       = 8;
static const int  HOLD_CYCLES = 196078;

static bool readsAlike(const InputDevices& devices, const InputDevices& expected) {
  for (int address = UTILIN; address < UTILIN + WORDS; address++) {
    if (devices.read(address) != expected.read(address)) {
      return false;
    }
  }
  return true;
}

TEST_CASE("InputPacer holds each change two display fields, 196078 cycles of 170 ns (2 x 1/60 s, manual 4.1 and appendix D), as the Alto OS keyboard handler samples the keys once a field") {
  const long long holdCycles = InputPacer::HOLD_CYCLES;
  CHECK(holdCycles == HOLD_CYCLES);
}

TEST_CASE("InputPacer presses a host's key on the InputDevices at once when no change is being held") {
  InputDevices devices;
  InputDevices expected;
  InputPacer   pacer(&devices);
  pacer.keyDown(AltoKey::A);
  expected.keyDown(AltoKey::A);
  CHECK(readsAlike(devices, expected));
}

TEST_CASE("InputPacer holds a key's release until its press has been held two fields, so a keydown and a keyup between two browser frames reach the Alto OS's field interrupt") {
  const InputDevices idle;
  InputDevices       aDown;
  InputDevices       devices;
  InputPacer         pacer(&devices);
  aDown.keyDown(AltoKey::A);
  pacer.keyDown(AltoKey::A);
  pacer.keyUp(AltoKey::A);
  CHECK(readsAlike(devices, aDown));
  pacer.elapse(HOLD_CYCLES - 1);
  CHECK(readsAlike(devices, aDown));
  pacer.elapse(1);
  CHECK(readsAlike(devices, idle));
}

TEST_CASE("InputPacer applies one change per hold, in the order the host made them, as the Alto OS keyboard handler takes one key transition per field and reads the shift keys when it takes a key's: SHIFT_LEFT down, SLASH down, SLASH up, SHIFT_LEFT up") {
  const InputDevices idle;
  InputDevices       shift;
  InputDevices       shiftAndSlash;
  InputDevices       devices;
  InputPacer         pacer(&devices);
  shift.keyDown(AltoKey::SHIFT_LEFT);
  shiftAndSlash.keyDown(AltoKey::SHIFT_LEFT);
  shiftAndSlash.keyDown(AltoKey::SLASH);
  pacer.keyDown(AltoKey::SHIFT_LEFT);
  pacer.keyDown(AltoKey::SLASH);
  pacer.keyUp(AltoKey::SLASH);
  pacer.keyUp(AltoKey::SHIFT_LEFT);
  CHECK(readsAlike(devices, shift));
  pacer.elapse(HOLD_CYCLES);
  CHECK(readsAlike(devices, shiftAndSlash));
  pacer.elapse(HOLD_CYCLES);
  CHECK(readsAlike(devices, shift));
  pacer.elapse(HOLD_CYCLES);
  CHECK(readsAlike(devices, idle));
}

TEST_CASE("InputPacer applies a change at once when the previous one has been held two fields already, so typing slower than that is not delayed") {
  const InputDevices idle;
  InputDevices       devices;
  InputPacer         pacer(&devices);
  pacer.keyDown(AltoKey::A);
  pacer.elapse(HOLD_CYCLES);
  pacer.keyUp(AltoKey::A);
  CHECK(readsAlike(devices, idle));
}
