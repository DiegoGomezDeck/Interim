#include "doctest.h"

#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"
#include "input/KeysetKey.hpp"
#include "input/MouseButton.hpp"
#include "snapshot/SnapshotCopy.hpp"


static const int            UTILIN               = 0177030;
static const int            KBDAD                = 0177034;
static const int            KEYBOARD_WORDS       = 4;
static const int            ORGAN_KEYBOARD       = 0177140;
static const int            ORGAN_KEYBOARD_WORDS = 16;
static const unsigned short IDLE_KEYS            = 0177777;
static const unsigned short IDLE_UTILIN          = 0176777;
static const unsigned short IDLE_ORGAN_KEYS      = 0176000;
static const unsigned short UNMAPPED             = 0;
static const int            X_PLUS               = 6;
static const int            NO_MOTION            = 0;

TEST_CASE("InputDevices reads idle: 176777 in UTILIN (177030B-177033B), bit 6 THE SWITCH in its normal position (217173G sh.15), where ContrAlto 2 reads 177777, and all ones in the keyboard words at KBDAD (177034B-177037B), as ContrAlto 2") {
  const InputDevices devices;
  for (int address = UTILIN; address < KBDAD; address++) {
    CHECK(devices.read(address) == IDLE_UTILIN);
  }
  for (int address = KBDAD; address < KBDAD + KEYBOARD_WORDS; address++) {
    CHECK(devices.read(address) == IDLE_KEYS);
  }
}

TEST_CASE("InputDevices reads the idle organ keyboard, 176000B, at its sixteen addresses, 177140B-177157B, as ContrAlto 2, where BlackJack reads 177140B") {
  const InputDevices devices;
  for (int address = ORGAN_KEYBOARD; address < ORGAN_KEYBOARD + ORGAN_KEYBOARD_WORDS; address++) {
    CHECK(devices.read(address) == IDLE_ORGAN_KEYS);
  }
  CHECK(devices.read(ORGAN_KEYBOARD - 1) == UNMAPPED);
  CHECK(devices.read(ORGAN_KEYBOARD + ORGAN_KEYBOARD_WORDS) == UNMAPPED);
}

TEST_CASE("InputDevices reads all ones at XBUS, 177020B-177023B: MADR.A65 decodes it (IOSEL 7) and the mux's D7 inputs come from J2 with no pull-up and no board on them, so open TTL reads 1 (217173G sh.15-16), where ContrAlto 2 reads 0") {
  const int          xbus      = 0177020;
  const int          xbusWords = 4;
  const InputDevices devices;
  for (int address = xbus; address < xbus + xbusWords; address++) {
    CHECK(devices.read(address) == 0177777);
  }
  CHECK(devices.read(xbus - 1) == UNMAPPED);
  CHECK(devices.read(xbus + xbusWords) == UNMAPPED);
}

TEST_CASE("InputDevices reads 0 at the rest of the I/O area, where no device is emulated yet") {
  const int          firstIOAddress = 0177000;
  const int          lastAddress    = 0177777;
  const InputDevices devices;
  CHECK(devices.read(firstIOAddress) == UNMAPPED);
  CHECK(devices.read(UTILIN - 1) == UNMAPPED);
  CHECK(devices.read(KBDAD + KEYBOARD_WORDS) == UNMAPPED);
  CHECK(devices.read(lastAddress) == UNMAPPED);
}

TEST_CASE("InputDevices ignores writes: the keyboard, UTILIN and the organ keyboard are inputs, and ContrAlto 2 ignores organ keyboard writes too") {
  const unsigned short zero = 0;
  InputDevices         devices;
  devices.write(UTILIN, zero);
  devices.write(KBDAD, zero);
  devices.write(ORGAN_KEYBOARD, zero);
  CHECK(devices.read(UTILIN) == IDLE_UTILIN);
  CHECK(devices.read(KBDAD) == IDLE_KEYS);
  CHECK(devices.read(ORGAN_KEYBOARD) == IDLE_ORGAN_KEYS);
}

TEST_CASE("InputDevices passes a host's key down and up to the keyboard words: A is word 1, bit 5 (manual figure 6)") {
  const int            word1 = KBDAD + 1;
  const unsigned short aDown = 0175777;
  InputDevices         devices;
  devices.keyDown(AltoKey::A);
  CHECK(devices.read(word1) == aDown);
  devices.keyUp(AltoKey::A);
  CHECK(devices.read(word1) == IDLE_KEYS);
}

TEST_CASE("InputDevices passes a host's mouse buttons and keyset keys to UTILIN, which its four addresses read alike, and never to the keyboard: RED is bit 13, KEY_0 bit 8") {
  const unsigned short redAndKey0Down = 0176573;
  InputDevices         devices;
  devices.mouseButtonDown(MouseButton::RED);
  devices.keysetKeyDown(KeysetKey::KEY_0);
  for (int address = UTILIN; address < KBDAD; address++) {
    CHECK(devices.read(address) == redAndKey0Down);
  }
  CHECK(devices.read(KBDAD) == IDLE_KEYS);
  devices.mouseButtonUp(MouseButton::RED);
  devices.keysetKeyUp(KeysetKey::KEY_0);
  CHECK(devices.read(UTILIN) == IDLE_UTILIN);
}

TEST_CASE("InputDevices has the AIMMouse the processor's BS READ_MOUSE reads: an X count right reads 6 once") {
  const int    oneRight = 1;
  InputDevices devices;
  devices.mouse()->move(oneRight, 0);
  CHECK(devices.mouse()->readMouse() == X_PLUS);
  CHECK(devices.mouse()->readMouse() == NO_MOTION);
}

TEST_CASE("InputDevices restored from a snapshot has the keyboard, UTILIN and mouse they were saved with") {
  const int    kbdad = 0177034;
  const int    words = 4;
  const int    reads = 500;
  InputDevices saved;
  InputDevices restored;
  saved.keyDown(AltoKey::A);
  saved.mouseButtonDown(MouseButton::YELLOW);
  saved.keysetKeyDown(KeysetKey::KEY_0);
  saved.mouse()->move(1, 0);
  saved.mouse()->readMouse();
  saved.mouse()->move(0, -1);
  SnapshotCopy::copy(saved, &restored);
  for (int word = 0; word < words; word++) {
    CHECK(restored.read(kbdad + word) == saved.read(kbdad + word));
  }
  CHECK(restored.read(UTILIN) == saved.read(UTILIN));
  for (int read = 0; read < reads; read++) {
    REQUIRE(restored.mouse()->readMouse() == saved.mouse()->readMouse());
  }
}
