#include "doctest.h"

#include "input/AltoKey.hpp"
#include "input/KeySettling.hpp"
#include "snapshot/SnapshotCopy.hpp"


static const int SETTLED_CYCLES = 588000;

TEST_CASE("KeySettling settles a key six display fields after it changes, 588000 cycles (6 x the 98000 cycles between DVT wakeups, manual 4.1), as Smalltalk-80 reads the keyboard up to five fields apart") {
  const long long settledCycles = KeySettling::SETTLED_CYCLES;
  CHECK(settledCycles == SETTLED_CYCLES);
}

TEST_CASE("KeySettling is not ready for a key to change again until its last change has settled, so neither a press nor the release between two presses of the same key is missed") {
  KeySettling settling;
  CHECK(settling.isReadyFor(AltoKey::A));
  settling.keyChanged(AltoKey::A);
  CHECK_FALSE(settling.isReadyFor(AltoKey::A));
  settling.elapse(SETTLED_CYCLES - 1);
  CHECK_FALSE(settling.isReadyFor(AltoKey::A));
  settling.elapse(1);
  CHECK(settling.isReadyFor(AltoKey::A));
}

TEST_CASE("KeySettling is ready for a key while another settles, as a typist presses the next key before the last one is up") {
  KeySettling settling;
  settling.keyChanged(AltoKey::A);
  CHECK(settling.isReadyFor(AltoKey::B));
}

TEST_CASE("KeySettling is ready for no key until SHIFT, CTRL or LOCK has settled, as the keyboard handlers of Smalltalk-80 take the key of the first word that changed, maybe before the SHIFT in a later one") {
  for (const AltoKey modifier : { AltoKey::SHIFT_LEFT, AltoKey::SHIFT_RIGHT, AltoKey::CTRL, AltoKey::LOCK }) {
    KeySettling settling;
    settling.keyChanged(modifier);
    settling.elapse(SETTLED_CYCLES - 1);
    CHECK_FALSE(settling.isReadyFor(AltoKey::A));
    settling.elapse(1);
    CHECK(settling.isReadyFor(AltoKey::A));
  }
}

TEST_CASE("KeySettling is ready for SHIFT, CTRL or LOCK only when every key has settled, so a key is read with the modifiers it was typed with") {
  for (const AltoKey modifier : { AltoKey::SHIFT_LEFT, AltoKey::SHIFT_RIGHT, AltoKey::CTRL, AltoKey::LOCK }) {
    KeySettling settling;
    settling.keyChanged(AltoKey::A);
    settling.elapse(SETTLED_CYCLES - 1);
    CHECK_FALSE(settling.isReadyFor(modifier));
    settling.elapse(1);
    CHECK(settling.isReadyFor(modifier));
  }
}

TEST_CASE("KeySettling is at rest when every key has settled") {
  KeySettling settling;
  CHECK(settling.isAtRest());
  settling.keyChanged(AltoKey::A);
  settling.elapse(1);
  settling.keyChanged(AltoKey::B);
  settling.elapse(SETTLED_CYCLES - 1);
  CHECK_FALSE(settling.isAtRest());
  settling.elapse(1);
  CHECK(settling.isAtRest());
}

TEST_CASE("KeySettling restored from a snapshot settles each key when the one saved does") {
  KeySettling saved;
  KeySettling restored;
  saved.elapse(12345);
  saved.keyChanged(AltoKey::SHIFT_LEFT);
  saved.elapse(100000);
  saved.keyChanged(AltoKey::A);
  saved.elapse(70000);
  restored.keyChanged(AltoKey::B);
  SnapshotCopy::copy(saved, &restored);
  const int step = 1000;
  for (int elapsed = 0; elapsed <= SETTLED_CYCLES; elapsed += step) {
    CHECK(restored.isReadyFor(AltoKey::A) == saved.isReadyFor(AltoKey::A));
    CHECK(restored.isReadyFor(AltoKey::B) == saved.isReadyFor(AltoKey::B));
    CHECK(restored.isReadyFor(AltoKey::SHIFT_LEFT) == saved.isReadyFor(AltoKey::SHIFT_LEFT));
    CHECK(restored.isAtRest() == saved.isAtRest());
    saved.elapse(step);
    restored.elapse(step);
  }
}
