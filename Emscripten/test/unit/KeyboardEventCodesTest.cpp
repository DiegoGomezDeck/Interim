#include "doctest.h"

#include "KeyboardEventCodes.hpp"
#include "input/AltoKey.hpp"
#include "input/KeysetKey.hpp"

#include <set>
#include <string>


static const int ALTO_KEYS = 61;

TEST_CASE("KeyboardEventCodes maps the codes of the letter and digit keys (KeyA, Digit0) to the AltoKeys of the same name") {
  const KeyboardEventCodes codes;
  CHECK(codes.altoKey("KeyA") == AltoKey::A);
  CHECK(codes.altoKey("KeyM") == AltoKey::M);
  CHECK(codes.altoKey("KeyZ") == AltoKey::Z);
  CHECK(codes.altoKey("Digit0") == AltoKey::DIGIT_0);
  CHECK(codes.altoKey("Digit9") == AltoKey::DIGIT_9);
}

TEST_CASE("KeyboardEventCodes maps the other keys as ContrAlto 2 does: arrows to ARROW and LF, F1-F3 to the blank keys, F4 to LOCK") {
  const KeyboardEventCodes codes;
  const std::string        browserCodes[] = {
    "Space", "Period", "Comma", "Quote", "Backslash", "IntlBackslash", "Slash", "Equal", "Minus", "Escape",
    "Delete", "ArrowLeft", "ShiftLeft", "ShiftRight", "ControlLeft", "ControlRight", "Enter", "F1", "F2", "F3",
    "F4", "Backspace", "Tab", "Semicolon", "BracketLeft", "BracketRight", "ArrowDown"
  };
  const AltoKey            altoKeys[]     = {
    AltoKey::SPACE, AltoKey::PERIOD, AltoKey::COMMA, AltoKey::QUOTE, AltoKey::BACKSLASH, AltoKey::BACKSLASH,
    AltoKey::SLASH, AltoKey::PLUS, AltoKey::MINUS, AltoKey::ESC, AltoKey::DEL, AltoKey::ARROW, AltoKey::SHIFT_LEFT,
    AltoKey::SHIFT_RIGHT, AltoKey::CTRL, AltoKey::CTRL, AltoKey::RETURN, AltoKey::BLANK_TOP, AltoKey::BLANK_MIDDLE,
    AltoKey::BLANK_BOTTOM, AltoKey::LOCK, AltoKey::BS, AltoKey::TAB, AltoKey::SEMICOLON, AltoKey::LEFT_BRACKET,
    AltoKey::RIGHT_BRACKET, AltoKey::LF
  };
  for (int index = 0; index < (int) (sizeof(altoKeys) / sizeof(altoKeys[0])); index++) {
    CAPTURE(browserCodes[index]);
    CHECK(codes.isAltoKey(browserCodes[index]));
    CHECK(codes.altoKey(browserCodes[index]) == altoKeys[index]);
  }
}

TEST_CASE("KeyboardEventCodes reaches every one of the 61 AltoKeys from some code") {
  const KeyboardEventCodes codes;
  std::set<int>            reached;
  for (char letter = 'A'; letter <= 'Z'; letter++) {
    reached.insert((int) codes.altoKey(std::string("Key") + letter));
  }
  for (char digit = '0'; digit <= '9'; digit++) {
    reached.insert((int) codes.altoKey(std::string("Digit") + digit));
  }
  const char* const others[] = {
    "Space", "Period", "Comma", "Quote", "Backslash", "Slash", "Equal", "Minus", "Escape", "Delete", "ArrowLeft",
    "ShiftLeft", "ShiftRight", "ControlLeft", "Enter", "F1", "F2", "F3", "F4", "Backspace", "Tab", "Semicolon",
    "BracketLeft", "BracketRight", "ArrowDown"
  };
  for (const char* other : others) {
    reached.insert((int) codes.altoKey(other));
  }
  CHECK(reached.size() == ALTO_KEYS);
}

TEST_CASE("KeyboardEventCodes maps F5-F9 to the keyset's KEY_0-KEY_4, as ContrAlto 2 does, and not to AltoKeys") {
  const KeyboardEventCodes codes;
  CHECK(codes.isKeysetKey("F5"));
  CHECK(!codes.isAltoKey("F5"));
  CHECK(codes.keysetKey("F5") == KeysetKey::KEY_0);
  CHECK(codes.keysetKey("F6") == KeysetKey::KEY_1);
  CHECK(codes.keysetKey("F7") == KeysetKey::KEY_2);
  CHECK(codes.keysetKey("F8") == KeysetKey::KEY_3);
  CHECK(codes.keysetKey("F9") == KeysetKey::KEY_4);
  CHECK(!codes.isKeysetKey("KeyA"));
}

TEST_CASE("KeyboardEventCodes leaves the codes of keys the Alto lacks to the browser: neither an AltoKey nor a keyset key") {
  const KeyboardEventCodes codes;
  CHECK(!codes.isAltoKey("F12"));
  CHECK(!codes.isKeysetKey("F12"));
  CHECK(!codes.isAltoKey("MetaLeft"));
  CHECK(codes.isAltoKey("KeyA"));
}
