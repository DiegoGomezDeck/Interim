#include "doctest.h"

#include "fakes/InputObserverSpy.hpp"
#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"
#include "input/InputPacer.hpp"
#include "input/KeysetKey.hpp"
#include "input/MouseButton.hpp"
#include "snapshot/SnapshotCopy.hpp"


static const int  UTILIN                   = 0177030;
static const int  WORDS                    = 8;
static const int  LINE_LENGTH              = 40;
static const int  SLOWEST_READING_CYCLES   = 490000;
static const int  HOLD_CYCLES              = 196000;
static const int  KEY_SETTLED_CYCLES       = 588000;
static const int  MOUSE_BUTTON_HOLD_CYCLES = 588000;
static const int  KEYSET_KEY_HOLD_CYCLES   = 588000;

static bool readsAlike(const InputDevices& devices, const InputDevices& expected) {
  for (int address = UTILIN; address < UTILIN + WORDS; address++) {
    if (devices.read(address) != expected.read(address)) {
      return false;
    }
  }
  return true;
}

static void typeShifted(InputPacer* pacer, AltoKey key) {
  pacer->keyDown(AltoKey::SHIFT_LEFT);
  pacer->keyDown(key);
  pacer->keyUp(key);
  pacer->keyUp(AltoKey::SHIFT_LEFT);
}

TEST_CASE("InputPacer holds each change of a key two display fields before the change of another, 196000 cycles (2 x the 98000 cycles between DVT wakeups, manual 4.1), as the Alto OS keyboard handler samples the keys once a field") {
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

TEST_CASE("InputPacer holds a key's release six fields after its press, 588000 cycles, as Smalltalk-80 reads the keyboard up to five fields apart, so a keydown and a keyup between two browser frames reach it") {
  const InputDevices idle;
  InputDevices       aDown;
  InputDevices       devices;
  InputPacer         pacer(&devices);
  aDown.keyDown(AltoKey::A);
  pacer.keyDown(AltoKey::A);
  pacer.keyUp(AltoKey::A);
  CHECK(readsAlike(devices, aDown));
  pacer.elapse(KEY_SETTLED_CYCLES - 1);
  CHECK(readsAlike(devices, aDown));
  pacer.elapse(1);
  CHECK(readsAlike(devices, idle));
}

TEST_CASE("InputPacer holds a key up six fields before it presses it again, so both letters of a double one reach Smalltalk-80") {
  const InputDevices idle;
  InputDevices       lDown;
  InputDevices       devices;
  InputPacer         pacer(&devices);
  lDown.keyDown(AltoKey::L);
  pacer.keyDown(AltoKey::L);
  pacer.keyUp(AltoKey::L);
  pacer.keyDown(AltoKey::L);
  pacer.elapse(KEY_SETTLED_CYCLES);
  pacer.elapse(KEY_SETTLED_CYCLES - 1);
  CHECK(readsAlike(devices, idle));
  pacer.elapse(1);
  CHECK(readsAlike(devices, lDown));
}

TEST_CASE("InputPacer presses a key two fields after another changed, so a fast typist who presses the next key before the last one is up is not held back") {
  InputDevices aDown;
  InputDevices bothDown;
  InputDevices bDown;
  InputDevices devices;
  InputPacer   pacer(&devices);
  aDown.keyDown(AltoKey::A);
  bothDown.keyDown(AltoKey::A);
  bothDown.keyDown(AltoKey::B);
  bDown.keyDown(AltoKey::B);
  pacer.keyDown(AltoKey::A);
  pacer.keyDown(AltoKey::B);
  pacer.keyUp(AltoKey::A);
  pacer.elapse(HOLD_CYCLES - 1);
  CHECK(readsAlike(devices, aDown));
  pacer.elapse(1);
  CHECK(readsAlike(devices, bothDown));
  pacer.elapse(KEY_SETTLED_CYCLES - HOLD_CYCLES - 1);
  CHECK(readsAlike(devices, bothDown));
  pacer.elapse(1);
  CHECK(readsAlike(devices, bDown));
}

TEST_CASE("InputPacer applies one change at a time, in the order the host made them, with SHIFT settled before the key and the key before SHIFT is let go, as the keyboard handlers take one key transition per field and read the shift keys when they take a key's: SHIFT_LEFT down, SLASH down, SLASH up, SHIFT_LEFT up") {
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
  pacer.elapse(KEY_SETTLED_CYCLES - 1);
  CHECK(readsAlike(devices, shift));
  pacer.elapse(1);
  CHECK(readsAlike(devices, shiftAndSlash));
  pacer.elapse(KEY_SETTLED_CYCLES);
  CHECK(readsAlike(devices, shift));
  pacer.elapse(KEY_SETTLED_CYCLES);
  CHECK(readsAlike(devices, idle));
}

TEST_CASE("InputPacer applies a change at once when the previous one of its key has settled already, so typing slower than that is not delayed") {
  const InputDevices idle;
  InputDevices       devices;
  InputPacer         pacer(&devices);
  pacer.keyDown(AltoKey::A);
  pacer.elapse(KEY_SETTLED_CYCLES);
  pacer.keyUp(AltoKey::A);
  CHECK(readsAlike(devices, idle));
}

TEST_CASE("InputPacer holds a mouse button's release six fields after its press, 588000 cycles, as Smalltalk-76 reads the buttons up to four fields apart, so a quick click reaches it: RED") {
  const InputDevices idle;
  InputDevices       redDown;
  InputDevices       devices;
  InputPacer         pacer(&devices);
  redDown.mouseButtonDown(MouseButton::RED);
  pacer.mouseButtonDown(MouseButton::RED);
  pacer.mouseButtonUp(MouseButton::RED);
  CHECK(readsAlike(devices, redDown));
  pacer.elapse(MOUSE_BUTTON_HOLD_CYCLES - 1);
  CHECK(readsAlike(devices, redDown));
  pacer.elapse(1);
  CHECK(readsAlike(devices, idle));
}

TEST_CASE("InputPacer holds a mouse button's release six fields too, so the two clicks of a quick double click reach Smalltalk-76") {
  const InputDevices idle;
  InputDevices       redDown;
  InputDevices       devices;
  InputPacer         pacer(&devices);
  redDown.mouseButtonDown(MouseButton::RED);
  pacer.mouseButtonDown(MouseButton::RED);
  pacer.mouseButtonUp(MouseButton::RED);
  pacer.mouseButtonDown(MouseButton::RED);
  pacer.elapse(MOUSE_BUTTON_HOLD_CYCLES);
  pacer.elapse(MOUSE_BUTTON_HOLD_CYCLES - 1);
  CHECK(readsAlike(devices, idle));
  pacer.elapse(1);
  CHECK(readsAlike(devices, redDown));
}

TEST_CASE("InputPacer holds a keyset key's release six fields after its press, 588000 cycles, as it does a mouse button's, since the keyset shares UTILIN with the buttons: KEY_2") {
  const InputDevices idle;
  InputDevices       keyDown;
  InputDevices       devices;
  InputPacer         pacer(&devices);
  keyDown.keysetKeyDown(KeysetKey::KEY_2);
  pacer.keysetKeyDown(KeysetKey::KEY_2);
  pacer.keysetKeyUp(KeysetKey::KEY_2);
  CHECK(readsAlike(devices, keyDown));
  pacer.elapse(KEYSET_KEY_HOLD_CYCLES - 1);
  CHECK(readsAlike(devices, keyDown));
  pacer.elapse(1);
  CHECK(readsAlike(devices, idle));
}

TEST_CASE("InputPacer keeps a key, a mouse button and a keyset key in one line, in the order the host changed them") {
  InputDevices aDown;
  InputDevices aAndRedDown;
  InputDevices devices;
  InputPacer   pacer(&devices);
  aDown.keyDown(AltoKey::A);
  aAndRedDown.keyDown(AltoKey::A);
  aAndRedDown.mouseButtonDown(MouseButton::RED);
  pacer.keyDown(AltoKey::A);
  pacer.mouseButtonDown(MouseButton::RED);
  pacer.keysetKeyDown(KeysetKey::KEY_0);
  CHECK(readsAlike(devices, aDown));
  pacer.elapse(HOLD_CYCLES);
  CHECK(readsAlike(devices, aAndRedDown));
}

TEST_CASE("InputPacer ignores a keydown for a key the host holds down already, as browsers repeat keydown while a key is held, so the keyup is not held back by the repeats") {
  const InputDevices idle;
  InputDevices       devices;
  InputPacer         pacer(&devices);
  pacer.keyDown(AltoKey::A);
  pacer.keyDown(AltoKey::A);
  pacer.keyDown(AltoKey::A);
  pacer.keyUp(AltoKey::A);
  pacer.elapse(KEY_SETTLED_CYCLES);
  CHECK(readsAlike(devices, idle));
}

TEST_CASE("InputPacer ignores a release of a key, a mouse button or a keyset key the host never pressed, so it holds back no change") {
  InputDevices bDown;
  InputDevices devices;
  InputPacer   pacer(&devices);
  bDown.keyDown(AltoKey::B);
  pacer.keyUp(AltoKey::A);
  pacer.mouseButtonUp(MouseButton::YELLOW);
  pacer.keysetKeyUp(KeysetKey::KEY_1);
  pacer.keyDown(AltoKey::B);
  CHECK(readsAlike(devices, bDown));
}

TEST_CASE("InputPacer ignores a mouse button or keyset key pressed again while the host holds it down") {
  const InputDevices idle;
  InputDevices       devices;
  InputPacer         pacer(&devices);
  pacer.mouseButtonDown(MouseButton::BLUE);
  pacer.mouseButtonDown(MouseButton::BLUE);
  pacer.mouseButtonUp(MouseButton::BLUE);
  pacer.elapse(MOUSE_BUTTON_HOLD_CYCLES);
  CHECK(readsAlike(devices, idle));
  pacer.elapse(MOUSE_BUTTON_HOLD_CYCLES);
  pacer.keysetKeyDown(KeysetKey::KEY_3);
  pacer.keysetKeyDown(KeysetKey::KEY_3);
  pacer.keysetKeyUp(KeysetKey::KEY_3);
  pacer.elapse(KEYSET_KEY_HOLD_CYCLES);
  CHECK(readsAlike(devices, idle));
}

TEST_CASE("InputPacer clicks a mouse button as a host that presses and releases it at once: down six fields, then up") {
  const InputDevices idle;
  InputDevices       redDown;
  InputDevices       devices;
  InputPacer         pacer(&devices);
  redDown.mouseButtonDown(MouseButton::RED);
  pacer.mouseButtonClicked(MouseButton::RED);
  CHECK(readsAlike(devices, redDown));
  pacer.elapse(MOUSE_BUTTON_HOLD_CYCLES - 1);
  CHECK(readsAlike(devices, redDown));
  pacer.elapse(1);
  CHECK(readsAlike(devices, idle));
}

TEST_CASE("InputPacer ignores a click of a mouse button the host holds down, so the button stays down until the host releases it") {
  const InputDevices idle;
  InputDevices       redDown;
  InputDevices       devices;
  InputPacer         pacer(&devices);
  redDown.mouseButtonDown(MouseButton::RED);
  pacer.mouseButtonDown(MouseButton::RED);
  pacer.mouseButtonClicked(MouseButton::RED);
  pacer.elapse(MOUSE_BUTTON_HOLD_CYCLES);
  CHECK(readsAlike(devices, redDown));
  pacer.mouseButtonUp(MouseButton::RED);
  CHECK(readsAlike(devices, idle));
}

TEST_CASE("InputPacer keeps a line of 40 shifted letters typed 83 ms apart, faster than it presses them, until their turn, so a program that reads the keyboard every five fields sees the 40") {
  InputDevices shiftAndA;
  InputDevices devices;
  InputPacer   pacer(&devices);
  bool         down    = false;
  int          letters = 0;
  shiftAndA.keyDown(AltoKey::SHIFT_LEFT);
  shiftAndA.keyDown(AltoKey::A);
  for (int reading = 0; reading < LINE_LENGTH || pacer.hasWaitingChanges(); reading++) {
    if (reading < LINE_LENGTH) {
      typeShifted(&pacer, AltoKey::A);
    }
    pacer.elapse(SLOWEST_READING_CYCLES);
    const bool wasDown = down;
    down = readsAlike(devices, shiftAndA);
    letters += down && !wasDown ? 1 : 0;
  }
  CHECK(letters == LINE_LENGTH);
}

TEST_CASE("InputPacer applies its oldest held change at once when a host makes a change past the slots of InputChanges, so it loses no change and keeps their order") {
  const InputDevices idle;
  InputDevices       aDown;
  InputDevices       devices;
  InputPacer         pacer(&devices);
  aDown.keyDown(AltoKey::A);
  pacer.keyDown(AltoKey::A);
  for (int change = 0; change < InputChanges::CAPACITY; change += 2) {
    pacer.keyUp(AltoKey::A);
    pacer.keyDown(AltoKey::A);
  }
  CHECK(readsAlike(devices, aDown));
  pacer.keyUp(AltoKey::A);
  CHECK(readsAlike(devices, idle));
  for (int hold = 0; hold < InputChanges::CAPACITY; hold++) {
    pacer.elapse(KEY_SETTLED_CYCLES);
  }
  CHECK(readsAlike(devices, idle));
}

TEST_CASE("InputPacer tells whether it has changes waiting for their turn: none until a change comes while another is held, none once each has been applied") {
  InputDevices devices;
  InputPacer   pacer(&devices);
  CHECK_FALSE(pacer.hasWaitingChanges());
  pacer.keyDown(AltoKey::A);
  CHECK_FALSE(pacer.hasWaitingChanges());
  pacer.keyUp(AltoKey::A);
  CHECK(pacer.hasWaitingChanges());
  pacer.elapse(KEY_SETTLED_CYCLES);
  CHECK_FALSE(pacer.hasWaitingChanges());
}

TEST_CASE("InputPacer tells whether the host holds any key down, as the host made its changes, before they reach the InputDevices; mouse buttons and keyset keys are no keys") {
  InputDevices devices;
  InputPacer   pacer(&devices);
  CHECK_FALSE(pacer.isAnyKeyDown());
  pacer.mouseButtonDown(MouseButton::RED);
  pacer.keysetKeyDown(KeysetKey::KEY_0);
  CHECK_FALSE(pacer.isAnyKeyDown());
  pacer.keyDown(AltoKey::CTRL);
  CHECK(pacer.isAnyKeyDown());
  pacer.keyUp(AltoKey::CTRL);
  CHECK_FALSE(pacer.isAnyKeyDown());
}

TEST_CASE("InputPacer releases every key, mouse button and keyset key the host holds down, each paced as the host's own release, so an Alto that loses the host's input keeps none of them down") {
  const InputDevices idle;
  InputDevices       devices;
  InputPacer         pacer(&devices);
  pacer.keyDown(AltoKey::A);
  pacer.mouseButtonDown(MouseButton::RED);
  pacer.keysetKeyDown(KeysetKey::KEY_2);
  pacer.releaseAll();
  CHECK_FALSE(pacer.isAnyKeyDown());
  while (pacer.hasWaitingChanges()) {
    pacer.elapse(MOUSE_BUTTON_HOLD_CYCLES);
  }
  CHECK(readsAlike(devices, idle));
}

TEST_CASE("InputPacer releasing all when the host holds nothing down makes no change") {
  InputDevices devices;
  InputPacer   pacer(&devices);
  pacer.releaseAll();
  CHECK_FALSE(pacer.hasWaitingChanges());
}

TEST_CASE("InputPacer restored from a snapshot, with its InputDevices, paces on as the one saved: the changes waiting, the hold under way and what the host holds down") {
  const int    step  = 50000;
  const int    steps = 70;
  InputDevices savedDevices;
  InputDevices restoredDevices;
  InputPacer   saved(&savedDevices);
  InputPacer   restored(&restoredDevices);
  saved.keyDown(AltoKey::A);
  saved.keyUp(AltoKey::A);
  saved.mouseButtonDown(MouseButton::RED);
  saved.keysetKeyDown(KeysetKey::KEY_1);
  saved.keyDown(AltoKey::B);
  saved.elapse(step);
  SnapshotCopy::copy(savedDevices, &restoredDevices);
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.isAnyKeyDown() == saved.isAnyKeyDown());
  for (int elapsed = 0; elapsed < steps; elapsed++) {
    saved.elapse(step);
    restored.elapse(step);
    CHECK(restored.hasWaitingChanges() == saved.hasWaitingChanges());
    CHECK(readsAlike(restoredDevices, savedDevices));
  }
  saved.keyUp(AltoKey::B);
  restored.keyUp(AltoKey::B);
  CHECK(restored.hasWaitingChanges() == saved.hasWaitingChanges());
  CHECK(readsAlike(restoredDevices, savedDevices));
}

TEST_CASE("InputPacer is at rest with no change waiting and none held: not from a change until it has been held, and the changes made meanwhile too") {
  InputDevices devices;
  InputPacer   pacer(&devices);
  CHECK(pacer.isAtRest());
  pacer.keyDown(AltoKey::A);
  pacer.keyUp(AltoKey::A);
  CHECK_FALSE(pacer.isAtRest());
  pacer.elapse(KEY_SETTLED_CYCLES);
  CHECK_FALSE(pacer.isAtRest());
  pacer.elapse(KEY_SETTLED_CYCLES - 1);
  CHECK_FALSE(pacer.isAtRest());
  pacer.elapse(1);
  CHECK(pacer.isAtRest());
}

TEST_CASE("InputPacer at rest saves the same however long it has been so") {
  InputDevices devices;
  InputPacer   justAtRest(&devices);
  InputPacer   longAtRest(&devices);
  justAtRest.keyDown(AltoKey::A);
  longAtRest.keyDown(AltoKey::A);
  justAtRest.elapse(KEY_SETTLED_CYCLES);
  longAtRest.elapse(3 * KEY_SETTLED_CYCLES);
  longAtRest.elapse(KEY_SETTLED_CYCLES);
  CHECK(SnapshotCopy::savesTheSame(justAtRest, longAtRest));
}

TEST_CASE("InputPacer tells its observer of every key, mouse button and keyset key that changes, and not of one that is already down") {
  InputDevices     devices;
  InputPacer       pacer(&devices);
  InputObserverSpy observer;
  pacer.connect(&observer);
  pacer.keyDown(AltoKey::A);
  pacer.keyDown(AltoKey::A);
  CHECK(observer.arrivals() == 1);
  pacer.mouseButtonDown(MouseButton::RED);
  CHECK(observer.arrivals() == 2);
  pacer.keysetKeyDown(KeysetKey::KEY_0);
  CHECK(observer.arrivals() == 3);
  pacer.keyUp(AltoKey::A);
  CHECK(observer.arrivals() == 4);
}
