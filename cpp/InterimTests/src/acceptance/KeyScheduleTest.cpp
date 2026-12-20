#include "doctest.h"

#include "acceptance/KeySchedule.hpp"
#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"

#include <stdexcept>


TEST_SUITE_BEGIN("acceptance");

static const int KBDAD          = 0177034;
static const int KEYBOARD_WORDS = 4;
static const int FIRST_CYCLE    = 100;
static const int DOWN_CYCLES    = 20;
static const int UP_CYCLES      = 30;

static bool readsAlike(const InputDevices& devices, const InputDevices& expected) {
  bool alike = true;
  for (int address = KBDAD; address < KBDAD + KEYBOARD_WORDS; address++) {
    alike = alike && devices.read(address) == expected.read(address);
  }
  return alike;
}

TEST_CASE("KeySchedule presses the key it types at its first cycle, on the InputDevices' keyboard (KBDAD), and not before") {
  const InputDevices idle;
  InputDevices       aDown;
  InputDevices       devices;
  KeySchedule        schedule(&devices, FIRST_CYCLE, DOWN_CYCLES, UP_CYCLES);
  aDown.keyDown(AltoKey::A);
  schedule.type(AltoKey::A);
  schedule.playUntil(FIRST_CYCLE - 1);
  CHECK(readsAlike(devices, idle));
  schedule.playUntil(FIRST_CYCLE);
  CHECK(readsAlike(devices, aDown));
}

TEST_CASE("KeySchedule plays its keys up to a cycle past what an int holds, as a long Trident run reaches: a key held 2147483647 cycles is still down at cycle 2147483700") {
  const int    longDownCycles = 2147483647;
  InputDevices aDown;
  InputDevices devices;
  KeySchedule  schedule(&devices, FIRST_CYCLE, longDownCycles, UP_CYCLES);
  aDown.keyDown(AltoKey::A);
  schedule.type(AltoKey::A);
  schedule.playUntil(2147483700LL);
  CHECK(readsAlike(devices, aDown));
}

TEST_CASE("KeySchedule presses its first key at a first cycle past what an int holds") {
  const long long    firstCycle = 3000000000LL;
  const InputDevices idle;
  InputDevices       aDown;
  InputDevices       devices;
  KeySchedule        schedule(&devices, firstCycle, DOWN_CYCLES, UP_CYCLES);
  aDown.keyDown(AltoKey::A);
  schedule.type(AltoKey::A);
  schedule.playUntil(firstCycle - 1);
  CHECK(readsAlike(devices, idle));
  schedule.playUntil(firstCycle);
  CHECK(readsAlike(devices, aDown));
}

TEST_CASE("KeySchedule releases the key it pressed after its down cycles") {
  const InputDevices idle;
  InputDevices       aDown;
  InputDevices       devices;
  KeySchedule        schedule(&devices, FIRST_CYCLE, DOWN_CYCLES, UP_CYCLES);
  aDown.keyDown(AltoKey::A);
  schedule.type(AltoKey::A);
  schedule.playUntil(FIRST_CYCLE + DOWN_CYCLES - 1);
  CHECK(readsAlike(devices, aDown));
  schedule.playUntil(FIRST_CYCLE + DOWN_CYCLES);
  CHECK(readsAlike(devices, idle));
}

TEST_CASE("KeySchedule presses each next key typed its down and up cycles after the previous one, which is up by then, and releases it after its down cycles") {
  const int          secondCycle = FIRST_CYCLE + DOWN_CYCLES + UP_CYCLES;
  const InputDevices idle;
  InputDevices       bDown;
  InputDevices       devices;
  KeySchedule        schedule(&devices, FIRST_CYCLE, DOWN_CYCLES, UP_CYCLES);
  bDown.keyDown(AltoKey::B);
  schedule.type(AltoKey::A);
  schedule.type(AltoKey::B);
  schedule.playUntil(secondCycle - 1);
  CHECK(readsAlike(devices, idle));
  schedule.playUntil(secondCycle);
  CHECK(readsAlike(devices, bDown));
  schedule.playUntil(secondCycle + DOWN_CYCLES);
  CHECK(readsAlike(devices, idle));
}

TEST_CASE("KeySchedule refuses a key past its capacity") {
  InputDevices devices;
  KeySchedule  schedule(&devices, FIRST_CYCLE, DOWN_CYCLES, UP_CYCLES);
  for (int key = 0; key < KeySchedule::CAPACITY; key++) {
    schedule.type(AltoKey::A);
  }
  CHECK_THROWS_AS(schedule.type(AltoKey::A), std::logic_error);
}

TEST_SUITE_END();
