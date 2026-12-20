#include "doctest.h"

#include "input/AltoKey.hpp"
#include "input/HIDKeyCodes.hpp"
#include "input/KeysetKey.hpp"

#include <set>


static const int ALTO_KEYS                    = 61;
static const int KEYBOARD_A                   = 0x04;
static const int KEYBOARD_M                   = 0x10;
static const int KEYBOARD_Z                   = 0x1D;
static const int KEYBOARD_1                   = 0x1E;
static const int KEYBOARD_9                   = 0x26;
static const int KEYBOARD_0                   = 0x27;
static const int KEYBOARD_RETURN_OR_ENTER     = 0x28;
static const int KEYBOARD_ESCAPE              = 0x29;
static const int KEYBOARD_DELETE_OR_BACKSPACE = 0x2A;
static const int KEYBOARD_TAB                 = 0x2B;
static const int KEYBOARD_SPACEBAR            = 0x2C;
static const int KEYBOARD_HYPHEN              = 0x2D;
static const int KEYBOARD_EQUAL_SIGN          = 0x2E;
static const int KEYBOARD_OPEN_BRACKET        = 0x2F;
static const int KEYBOARD_CLOSE_BRACKET       = 0x30;
static const int KEYBOARD_BACKSLASH           = 0x31;
static const int KEYBOARD_SEMICOLON           = 0x33;
static const int KEYBOARD_QUOTE               = 0x34;
static const int KEYBOARD_COMMA               = 0x36;
static const int KEYBOARD_PERIOD              = 0x37;
static const int KEYBOARD_SLASH               = 0x38;
static const int KEYBOARD_CAPS_LOCK           = 0x39;
static const int KEYBOARD_F1                  = 0x3A;
static const int KEYBOARD_F2                  = 0x3B;
static const int KEYBOARD_F3                  = 0x3C;
static const int KEYBOARD_F4                  = 0x3D;
static const int KEYBOARD_F5                  = 0x3E;
static const int KEYBOARD_F6                  = 0x3F;
static const int KEYBOARD_F7                  = 0x40;
static const int KEYBOARD_F8                  = 0x41;
static const int KEYBOARD_F9                  = 0x42;
static const int KEYBOARD_F12                 = 0x45;
static const int KEYBOARD_DELETE_FORWARD      = 0x4C;
static const int KEYBOARD_LEFT_ARROW          = 0x50;
static const int KEYBOARD_DOWN_ARROW          = 0x51;
static const int KEYBOARD_NON_US_BACKSLASH    = 0x64;
static const int KEYBOARD_LEFT_CONTROL        = 0xE0;
static const int KEYBOARD_LEFT_SHIFT          = 0xE1;
static const int KEYBOARD_LEFT_GUI            = 0xE3;
static const int KEYBOARD_RIGHT_CONTROL       = 0xE4;
static const int KEYBOARD_RIGHT_SHIFT         = 0xE5;
static const int KEYBOARD_RIGHT_ALT           = 0xE6;
static const int KEYBOARD_RIGHT_GUI           = 0xE7;

TEST_CASE("HIDKeyCodes maps the USB HID usages of the letter and digit keys (keyboard page 0x07: a is 0x04, 1 is 0x1E, 0 is 0x27) to the AltoKeys of the same name") {
  const HIDKeyCodes codes;
  CHECK(codes.altoKey(KEYBOARD_A) == AltoKey::A);
  CHECK(codes.altoKey(KEYBOARD_M) == AltoKey::M);
  CHECK(codes.altoKey(KEYBOARD_Z) == AltoKey::Z);
  CHECK(codes.altoKey(KEYBOARD_1) == AltoKey::DIGIT_1);
  CHECK(codes.altoKey(KEYBOARD_9) == AltoKey::DIGIT_9);
  CHECK(codes.altoKey(KEYBOARD_0) == AltoKey::DIGIT_0);
}

TEST_CASE("HIDKeyCodes maps the other keys as KeyboardEventCodes maps the browser's codes: arrows to ARROW and LF, F1-F3 to the blank keys, F4 to LOCK") {
  const HIDKeyCodes codes;
  const int         usages[]   = {
    KEYBOARD_SPACEBAR, KEYBOARD_PERIOD, KEYBOARD_COMMA, KEYBOARD_QUOTE, KEYBOARD_BACKSLASH, KEYBOARD_NON_US_BACKSLASH,
    KEYBOARD_SLASH, KEYBOARD_EQUAL_SIGN, KEYBOARD_HYPHEN, KEYBOARD_ESCAPE, KEYBOARD_DELETE_FORWARD, KEYBOARD_LEFT_ARROW,
    KEYBOARD_LEFT_SHIFT, KEYBOARD_RIGHT_SHIFT, KEYBOARD_LEFT_CONTROL, KEYBOARD_RIGHT_CONTROL, KEYBOARD_RETURN_OR_ENTER,
    KEYBOARD_F1, KEYBOARD_F2, KEYBOARD_F3, KEYBOARD_F4, KEYBOARD_DELETE_OR_BACKSPACE, KEYBOARD_TAB, KEYBOARD_SEMICOLON,
    KEYBOARD_OPEN_BRACKET, KEYBOARD_CLOSE_BRACKET, KEYBOARD_DOWN_ARROW
  };
  const AltoKey     altoKeys[] = {
    AltoKey::SPACE, AltoKey::PERIOD, AltoKey::COMMA, AltoKey::QUOTE, AltoKey::BACKSLASH, AltoKey::BACKSLASH,
    AltoKey::SLASH, AltoKey::PLUS, AltoKey::MINUS, AltoKey::ESC, AltoKey::DEL, AltoKey::ARROW, AltoKey::SHIFT_LEFT,
    AltoKey::SHIFT_RIGHT, AltoKey::CTRL, AltoKey::CTRL, AltoKey::RETURN, AltoKey::BLANK_TOP, AltoKey::BLANK_MIDDLE,
    AltoKey::BLANK_BOTTOM, AltoKey::LOCK, AltoKey::BS, AltoKey::TAB, AltoKey::SEMICOLON, AltoKey::LEFT_BRACKET,
    AltoKey::RIGHT_BRACKET, AltoKey::LF
  };
  for (int index = 0; index < (int) (sizeof(altoKeys) / sizeof(altoKeys[0])); index++) {
    CAPTURE(usages[index]);
    CHECK(codes.isAltoKey(usages[index]));
    CHECK(codes.altoKey(usages[index]) == altoKeys[index]);
  }
}

TEST_CASE("HIDKeyCodes reaches every one of the 61 AltoKeys from some usage") {
  const HIDKeyCodes codes;
  std::set<int>     reached;
  for (int usage = KEYBOARD_A; usage <= KEYBOARD_0; usage++) {
    reached.insert((int) codes.altoKey(usage));
  }
  const int others[] = {
    KEYBOARD_SPACEBAR, KEYBOARD_PERIOD, KEYBOARD_COMMA, KEYBOARD_QUOTE, KEYBOARD_BACKSLASH, KEYBOARD_SLASH,
    KEYBOARD_EQUAL_SIGN, KEYBOARD_HYPHEN, KEYBOARD_ESCAPE, KEYBOARD_DELETE_FORWARD, KEYBOARD_LEFT_ARROW,
    KEYBOARD_LEFT_SHIFT, KEYBOARD_RIGHT_SHIFT, KEYBOARD_LEFT_CONTROL, KEYBOARD_RETURN_OR_ENTER, KEYBOARD_F1,
    KEYBOARD_F2, KEYBOARD_F3, KEYBOARD_F4, KEYBOARD_DELETE_OR_BACKSPACE, KEYBOARD_TAB, KEYBOARD_SEMICOLON,
    KEYBOARD_OPEN_BRACKET, KEYBOARD_CLOSE_BRACKET, KEYBOARD_DOWN_ARROW
  };
  for (const int other : others) {
    reached.insert((int) codes.altoKey(other));
  }
  CHECK(reached.size() == ALTO_KEYS);
}

TEST_CASE("HIDKeyCodes maps F5-F9 to the keyset's KEY_0-KEY_4, as KeyboardEventCodes does, and not to AltoKeys") {
  const HIDKeyCodes codes;
  CHECK(codes.isKeysetKey(KEYBOARD_F5));
  CHECK(!codes.isAltoKey(KEYBOARD_F5));
  CHECK(codes.keysetKey(KEYBOARD_F5) == KeysetKey::KEY_0);
  CHECK(codes.keysetKey(KEYBOARD_F6) == KeysetKey::KEY_1);
  CHECK(codes.keysetKey(KEYBOARD_F7) == KeysetKey::KEY_2);
  CHECK(codes.keysetKey(KEYBOARD_F8) == KeysetKey::KEY_3);
  CHECK(codes.keysetKey(KEYBOARD_F9) == KeysetKey::KEY_4);
  CHECK(!codes.isKeysetKey(KEYBOARD_A));
}

TEST_CASE("HIDKeyCodes leaves the usages of keys the Alto lacks to the system: F12, Caps Lock, Command (left GUI) and Option (right Alt) are neither an AltoKey nor a keyset key") {
  const HIDKeyCodes codes;
  const int         lacking[] = { KEYBOARD_F12, KEYBOARD_CAPS_LOCK, KEYBOARD_LEFT_GUI, KEYBOARD_RIGHT_ALT };
  for (const int usage : lacking) {
    CAPTURE(usage);
    CHECK(!codes.isAltoKey(usage));
    CHECK(!codes.isKeysetKey(usage));
  }
  CHECK(codes.isAltoKey(KEYBOARD_A));
}

TEST_CASE("HIDKeyCodes tells the usages of Command (left and right GUI), whose shortcuts, as Command-V, belong to iPadOS") {
  const HIDKeyCodes codes;
  CHECK(codes.isCommand(KEYBOARD_LEFT_GUI));
  CHECK(codes.isCommand(KEYBOARD_RIGHT_GUI));
  CHECK(!codes.isCommand(KEYBOARD_RIGHT_ALT));
  CHECK(!codes.isCommand(KEYBOARD_A));
}
