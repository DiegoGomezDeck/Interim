#include "doctest.h"

#include "fakes/KeyboardReadObserverSpy.hpp"
#include "input/AltoKey.hpp"
#include "input/Keyboard.hpp"
#include "snapshot/SnapshotCopy.hpp"

#include <vector>


static const int            KBDAD     = 0177034;
static const unsigned short IDLE_WORD = 0177777;

TEST_CASE("Keyboard reads all ones in its four words, KBDAD (177034B) to KBDAD+3, while no key is depressed (manual 5.1)") {
  const Keyboard keyboard;
  for (int word = 0; word < Keyboard::WORDS; word++) {
    CHECK(keyboard.read(KBDAD + word) == IDLE_WORD);
  }
}

TEST_CASE("Keyboard reads a depressed key as a 0 at its word and bit of manual figure 6, as ContrAlto 2 does for A, 5, BS, RETURN, SPACE, RSHIFT and LOCK") {
  const AltoKey        keys[]  = { AltoKey::A, AltoKey::DIGIT_5, AltoKey::BS, AltoKey::RETURN, AltoKey::SPACE,
                                   AltoKey::SHIFT_RIGHT, AltoKey::LOCK };
  const int            words[] = { 1, 0, 0, 2, 3, 3, 3 };
  const unsigned short reads[] = { 0175777, 0077777, 0177776, 0177767, 0177677, 0177767, 0177577 };
  for (int index = 0; index < 7; index++) {
    Keyboard keyboard;
    keyboard.press(keys[index]);
    for (int word = 0; word < Keyboard::WORDS; word++) {
      CHECK(keyboard.read(KBDAD + word) == (word == words[index] ? reads[index] : IDLE_WORD));
    }
  }
}

TEST_CASE("Keyboard reads several depressed keys at once, as ContrAlto 2 does for LSHIFT+A, CTRL+C, BLANK-TOP+BLANK-BOTTOM and ESC+DEL+LF") {
  Keyboard shiftA;
  shiftA.press(AltoKey::SHIFT_LEFT);
  shiftA.press(AltoKey::A);
  CHECK(shiftA.read(KBDAD + 1) == 0175777);
  CHECK(shiftA.read(KBDAD + 2) == 0177677);
  Keyboard controlC;
  controlC.press(AltoKey::CTRL);
  controlC.press(AltoKey::C);
  CHECK(controlC.read(KBDAD + 2) == 0171777);
  Keyboard blanks;
  blanks.press(AltoKey::BLANK_TOP);
  blanks.press(AltoKey::BLANK_BOTTOM);
  CHECK(blanks.read(KBDAD + 1) == 0177776);
  CHECK(blanks.read(KBDAD + 3) == 0177773);
  Keyboard escDelLF;
  escDelLF.press(AltoKey::ESC);
  escDelLF.press(AltoKey::DEL);
  escDelLF.press(AltoKey::LF);
  CHECK(escDelLF.read(KBDAD)     == 0177775);
  CHECK(escDelLF.read(KBDAD + 2) == 0137775);
}

TEST_CASE("Keyboard gives each of its 61 keys a bit of its own, so that pressing every key leaves only the 3 unused bits of figure 6 at 1: KBDAD+2[15] and KBDAD+3[14-15]") {
  Keyboard keyboard;
  for (int key = 0; key < Keyboard::KEY_COUNT; key++) {
    keyboard.press((AltoKey) key);
  }
  CHECK(keyboard.read(KBDAD)     == 0);
  CHECK(keyboard.read(KBDAD + 1) == 0);
  CHECK(keyboard.read(KBDAD + 2) == 0000001);
  CHECK(keyboard.read(KBDAD + 3) == 0000003);
}

TEST_CASE("Keyboard releases a key, leaving the others depressed, as ContrAlto 2 does for A and B down, then A up") {
  Keyboard keyboard;
  keyboard.press(AltoKey::A);
  keyboard.press(AltoKey::B);
  keyboard.release(AltoKey::A);
  CHECK(keyboard.read(KBDAD + 1) == IDLE_WORD);
  CHECK(keyboard.read(KBDAD + 2) == 0177377);
}

TEST_CASE("Keyboard ignores the release of a key that is not depressed, so that a host's unpaired key up never depresses it") {
  Keyboard keyboard;
  keyboard.release(AltoKey::A);
  keyboard.press(AltoKey::B);
  keyboard.release(AltoKey::B);
  keyboard.release(AltoKey::B);
  for (int word = 0; word < Keyboard::WORDS; word++) {
    CHECK(keyboard.read(KBDAD + word) == IDLE_WORD);
  }
}

TEST_CASE("Keyboard holds a key depressed twice until its first release, as a key has no count") {
  Keyboard keyboard;
  keyboard.press(AltoKey::A);
  keyboard.press(AltoKey::A);
  keyboard.release(AltoKey::A);
  CHECK(keyboard.read(KBDAD + 1) == IDLE_WORD);
}

TEST_CASE("Keyboard restored from a snapshot has the keys depressed that it was saved with") {
  const int words = 4;
  Keyboard  saved;
  Keyboard  restored;
  saved.press(AltoKey::A);
  saved.press(AltoKey::RETURN);
  restored.press(AltoKey::Z);
  SnapshotCopy::copy(saved, &restored);
  int depressedWords = 0;
  for (int word = 0; word < words; word++) {
    CHECK(restored.read(KBDAD + word) == saved.read(KBDAD + word));
    depressedWords += restored.read(KBDAD + word) != IDLE_WORD ? 1 : 0;
  }
  CHECK(depressedWords > 0);
}

TEST_CASE("Keyboard tells its KeyboardReadObserver each word that is read, 0 to 3") {
  Keyboard                keyboard;
  KeyboardReadObserverSpy observer;
  keyboard.connect(&observer);
  keyboard.read(KBDAD + 1);
  keyboard.read(KBDAD);
  CHECK(observer.wordsRead() == std::vector<int>({ 1, 0 }));
}
