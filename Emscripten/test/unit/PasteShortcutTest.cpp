#include "doctest.h"

#include "PasteShortcut.hpp"


static const bool CTRL     = true;
static const bool NO_CTRL  = false;
static const bool META     = true;
static const bool NO_META  = false;
static const bool APPLE    = true;
static const bool NO_APPLE = false;

TEST_CASE("PasteShortcut takes Cmd+V for paste on an Apple platform, and leaves Ctrl+V to the Alto there, where it is control-V") {
  const PasteShortcut shortcut(APPLE);
  CHECK(shortcut.isPaste("v", NO_CTRL, META));
  CHECK_FALSE(shortcut.isPaste("v", CTRL, NO_META));
  CHECK_FALSE(shortcut.isPaste("v", NO_CTRL, NO_META));
}

TEST_CASE("PasteShortcut takes Ctrl+V for paste on other platforms, and leaves V with the Meta key alone") {
  const PasteShortcut shortcut(NO_APPLE);
  CHECK(shortcut.isPaste("v", CTRL, NO_META));
  CHECK_FALSE(shortcut.isPaste("v", NO_CTRL, META));
  CHECK_FALSE(shortcut.isPaste("v", NO_CTRL, NO_META));
}

TEST_CASE("PasteShortcut goes by the character the key types, V in any keyboard layout, upper case with shift as in Ctrl+Shift+V, not by the key's position") {
  const PasteShortcut shortcut(NO_APPLE);
  CHECK(shortcut.isPaste("V", CTRL, NO_META));
  CHECK_FALSE(shortcut.isPaste("c", CTRL, NO_META));
  CHECK_FALSE(shortcut.isPaste("Control", CTRL, NO_META));
}

TEST_CASE("PasteShortcut tells an Apple platform by navigator.platform: MacIntel, iPhone, iPad, iPod") {
  CHECK(PasteShortcut::isApplePlatform("MacIntel"));
  CHECK(PasteShortcut::isApplePlatform("iPhone"));
  CHECK(PasteShortcut::isApplePlatform("iPad"));
  CHECK(PasteShortcut::isApplePlatform("iPod"));
  CHECK_FALSE(PasteShortcut::isApplePlatform("Win32"));
  CHECK_FALSE(PasteShortcut::isApplePlatform("Linux x86_64"));
  CHECK_FALSE(PasteShortcut::isApplePlatform(""));
}
