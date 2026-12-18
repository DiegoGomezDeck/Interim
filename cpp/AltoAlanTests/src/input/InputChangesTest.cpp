#include "doctest.h"

#include "input/AltoKey.hpp"
#include "input/InputChanges.hpp"
#include "input/InputDevices.hpp"
#include "input/KeysetKey.hpp"
#include "input/MouseButton.hpp"


static const int UTILIN = 0177030;
static const int KBDAD  = 0177034;
static const int WORDS  = 8;

static bool readsAlike(const InputDevices& devices, const InputDevices& expected) {
  for (int address = UTILIN; address < UTILIN + WORDS; address++) {
    if (devices.read(address) != expected.read(address)) {
      return false;
    }
  }
  return true;
}

TEST_CASE("InputChanges is empty until a host adds a change") {
  InputChanges changes;
  CHECK(changes.isEmpty());
  changes.addKey(AltoKey::A, true);
  CHECK(!changes.isEmpty());
}

TEST_CASE("InputChanges tells whether its first change is a mouse button's, not a key's or a keyset key's") {
  InputDevices devices;
  InputChanges changes;
  changes.addKey(AltoKey::A, true);
  changes.addMouseButton(MouseButton::RED, true);
  changes.addKeysetKey(KeysetKey::KEY_4, true);
  CHECK(!changes.isFirstMouseButton());
  changes.applyFirstTo(&devices);
  CHECK(changes.isFirstMouseButton());
  changes.applyFirstTo(&devices);
  CHECK(!changes.isFirstMouseButton());
}

TEST_CASE("InputChanges tells whether its first change is a keyset key's, not a key's or a mouse button's") {
  InputDevices devices;
  InputChanges changes;
  changes.addKey(AltoKey::A, true);
  changes.addKeysetKey(KeysetKey::KEY_4, true);
  changes.addMouseButton(MouseButton::RED, true);
  CHECK(!changes.isFirstKeysetKey());
  changes.applyFirstTo(&devices);
  CHECK(changes.isFirstKeysetKey());
  changes.applyFirstTo(&devices);
  CHECK(!changes.isFirstKeysetKey());
}

TEST_CASE("InputChanges applies its first change to the InputDevices and then drops it: a key down, a key up, a mouse button and a keyset key, each in the order added") {
  InputDevices devices;
  InputDevices expected;
  InputChanges changes;
  changes.addKey(AltoKey::A, true);
  changes.addMouseButton(MouseButton::RED, true);
  changes.addKeysetKey(KeysetKey::KEY_4, true);
  changes.addKey(AltoKey::A, false);
  changes.addMouseButton(MouseButton::RED, false);
  changes.addKeysetKey(KeysetKey::KEY_4, false);
  expected.keyDown(AltoKey::A);
  changes.applyFirstTo(&devices);
  CHECK(readsAlike(devices, expected));
  expected.mouseButtonDown(MouseButton::RED);
  changes.applyFirstTo(&devices);
  CHECK(readsAlike(devices, expected));
  expected.keysetKeyDown(KeysetKey::KEY_4);
  changes.applyFirstTo(&devices);
  CHECK(readsAlike(devices, expected));
  expected.keyUp(AltoKey::A);
  changes.applyFirstTo(&devices);
  CHECK(readsAlike(devices, expected));
  expected.mouseButtonUp(MouseButton::RED);
  changes.applyFirstTo(&devices);
  CHECK(readsAlike(devices, expected));
  expected.keysetKeyUp(KeysetKey::KEY_4);
  changes.applyFirstTo(&devices);
  CHECK(readsAlike(devices, expected));
  CHECK(changes.isEmpty());
}

TEST_CASE("InputChanges is full at its 64 slots and keeps handing out changes first in, first out long after they have been used once") {
  const int    adds = 3 * InputChanges::CAPACITY;
  InputDevices devices;
  InputChanges changes;
  for (int add = 0; add < InputChanges::CAPACITY; add++) {
    CHECK(!changes.isFull());
    changes.addKey(AltoKey::A, add % 2 == 0);
  }
  CHECK(changes.isFull());
  for (int add = 0; add < adds; add++) {
    changes.applyFirstTo(&devices);
    changes.addKey(AltoKey::A, add % 2 == 0);
  }
  for (int apply = 0; apply < InputChanges::CAPACITY; apply++) {
    changes.applyFirstTo(&devices);
  }
  CHECK(changes.isEmpty());
  CHECK(devices.read(KBDAD + 1) == 0177777);
}
