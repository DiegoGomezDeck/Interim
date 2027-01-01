#include "doctest.h"

#include "input/AltoKey.hpp"
#include "input/BootKeys.hpp"
#include "input/Keyboard.hpp"
#include "snapshot/SnapshotCopy.hpp"
#include "snapshot/SnapshotEntries.hpp"


static const int            KBDAD      = 0177034;
static const int            KBDAD_1    = 0177035;
static const unsigned short IDLE_WORD  = 0177777;
static const unsigned short WITH_BS    = 0177776;
static const unsigned short WITH_QUOTE = 0177767;

TEST_CASE("BootKeys holds its keys down until the Alto has read the words of all of them: BS, which the boot microcode reads at 177034B, and quote, which the Ethernet boot loader reads at 177035B when it arrives (AltoIICode3.mu; EtherBootLoader.asm)") {
  Keyboard keyboard;
  BootKeys bootKeys(&keyboard);
  keyboard.connect(&bootKeys);
  bootKeys.hold({ AltoKey::BS, AltoKey::QUOTE });
  CHECK(bootKeys.areHeld());
  CHECK(keyboard.read(KBDAD) == WITH_BS);
  bootKeys.releaseOnceRead();
  CHECK(bootKeys.areHeld());
  CHECK(keyboard.read(KBDAD) == WITH_BS);
  CHECK(keyboard.read(KBDAD_1) == WITH_QUOTE);
  bootKeys.releaseOnceRead();
  CHECK_FALSE(bootKeys.areHeld());
  CHECK(keyboard.read(KBDAD) == IDLE_WORD);
  CHECK(keyboard.read(KBDAD_1) == IDLE_WORD);
}

TEST_CASE("BootKeys that holds only BS, which boots DMT from the Ethernet, does not wait for the Alto to read another word") {
  Keyboard keyboard;
  BootKeys bootKeys(&keyboard);
  keyboard.connect(&bootKeys);
  bootKeys.hold({ AltoKey::BS });
  keyboard.read(KBDAD);
  bootKeys.releaseOnceRead();
  CHECK_FALSE(bootKeys.areHeld());
}

TEST_CASE("BootKeys that holds nothing leaves the keys that are down as they are") {
  Keyboard keyboard;
  BootKeys bootKeys(&keyboard);
  keyboard.connect(&bootKeys);
  keyboard.press(AltoKey::BS);
  bootKeys.releaseOnceRead();
  CHECK_FALSE(bootKeys.areHeld());
  CHECK(keyboard.read(KBDAD) == WITH_BS);
}

TEST_CASE("BootKeys restored from a snapshot goes on holding its keys until the words that the Alto had not read are read") {
  Keyboard keyboard;
  BootKeys bootKeys(&keyboard);
  Keyboard restoredKeyboard;
  BootKeys restored(&restoredKeyboard);
  keyboard.connect(&bootKeys);
  restoredKeyboard.connect(&restored);
  bootKeys.hold({ AltoKey::BS, AltoKey::QUOTE });
  keyboard.read(KBDAD);
  SnapshotCopy::copy(keyboard, &restoredKeyboard);
  SnapshotCopy::copy(bootKeys, &restored);
  restored.releaseOnceRead();
  CHECK(restored.areHeld());
  CHECK(restoredKeyboard.read(KBDAD_1) == WITH_QUOTE);
  restored.releaseOnceRead();
  CHECK_FALSE(restored.areHeld());
  CHECK(restoredKeyboard.read(KBDAD) == IDLE_WORD);
}

TEST_CASE("BootKeys restored from a snapshot of a version without them holds no keys") {
  Keyboard keyboard;
  BootKeys bootKeys(&keyboard);
  keyboard.connect(&bootKeys);
  bootKeys.hold({ AltoKey::BS });
  SnapshotEntries::section().restore(&bootKeys);
  CHECK_FALSE(bootKeys.areHeld());
}
