#include "doctest.h"

#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"
#include "input/KeySchedule.hpp"


static const int KBDAD          = 0177034;
static const int KEYBOARD_WORDS = 4;
static const int FIRST_CYCLE    = 100;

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
  KeySchedule        schedule(&devices, FIRST_CYCLE);
  aDown.keyDown(AltoKey::A);
  schedule.type(AltoKey::A);
  schedule.playUntil(FIRST_CYCLE - 1);
  CHECK(readsAlike(devices, idle));
  schedule.playUntil(FIRST_CYCLE);
  CHECK(readsAlike(devices, aDown));
}
