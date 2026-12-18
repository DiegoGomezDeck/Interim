#include "HIDKeyCodes.hpp"


HIDKeyCodes::HIDKeyCodes() {
  addLetters();
  addDigits();
  addOthers();
  addKeysetKeys();
}

void HIDKeyCodes::addLetters() {
  const AltoKey letters[] = {
    AltoKey::A, AltoKey::B, AltoKey::C, AltoKey::D, AltoKey::E, AltoKey::F, AltoKey::G, AltoKey::H, AltoKey::I,
    AltoKey::J, AltoKey::K, AltoKey::L, AltoKey::M, AltoKey::N, AltoKey::O, AltoKey::P, AltoKey::Q, AltoKey::R,
    AltoKey::S, AltoKey::T, AltoKey::U, AltoKey::V, AltoKey::W, AltoKey::X, AltoKey::Y, AltoKey::Z
  };
  int usage = KEYBOARD_A;
  for (const AltoKey letter : letters) {
    _altoKeys[usage++] = letter;
  }
}

void HIDKeyCodes::addDigits() {
  const AltoKey digits[] = {
    AltoKey::DIGIT_1, AltoKey::DIGIT_2, AltoKey::DIGIT_3, AltoKey::DIGIT_4, AltoKey::DIGIT_5, AltoKey::DIGIT_6,
    AltoKey::DIGIT_7, AltoKey::DIGIT_8, AltoKey::DIGIT_9
  };
  int usage = KEYBOARD_1;
  for (const AltoKey digit : digits) {
    _altoKeys[usage++] = digit;
  }
  _altoKeys[KEYBOARD_0] = AltoKey::DIGIT_0;
}

void HIDKeyCodes::addOthers() {
  _altoKeys[KEYBOARD_SPACEBAR]            = AltoKey::SPACE;
  _altoKeys[KEYBOARD_PERIOD]              = AltoKey::PERIOD;
  _altoKeys[KEYBOARD_COMMA]               = AltoKey::COMMA;
  _altoKeys[KEYBOARD_QUOTE]               = AltoKey::QUOTE;
  _altoKeys[KEYBOARD_BACKSLASH]           = AltoKey::BACKSLASH;
  _altoKeys[KEYBOARD_NON_US_BACKSLASH]    = AltoKey::BACKSLASH;
  _altoKeys[KEYBOARD_SLASH]               = AltoKey::SLASH;
  _altoKeys[KEYBOARD_EQUAL_SIGN]          = AltoKey::PLUS;
  _altoKeys[KEYBOARD_HYPHEN]              = AltoKey::MINUS;
  _altoKeys[KEYBOARD_ESCAPE]              = AltoKey::ESC;
  _altoKeys[KEYBOARD_DELETE_FORWARD]      = AltoKey::DEL;
  _altoKeys[KEYBOARD_LEFT_ARROW]          = AltoKey::ARROW;
  _altoKeys[KEYBOARD_LEFT_SHIFT]          = AltoKey::SHIFT_LEFT;
  _altoKeys[KEYBOARD_RIGHT_SHIFT]         = AltoKey::SHIFT_RIGHT;
  _altoKeys[KEYBOARD_LEFT_CONTROL]        = AltoKey::CTRL;
  _altoKeys[KEYBOARD_RIGHT_CONTROL]       = AltoKey::CTRL;
  _altoKeys[KEYBOARD_RETURN_OR_ENTER]     = AltoKey::RETURN;
  _altoKeys[KEYBOARD_F1]                  = AltoKey::BLANK_TOP;
  _altoKeys[KEYBOARD_F2]                  = AltoKey::BLANK_MIDDLE;
  _altoKeys[KEYBOARD_F3]                  = AltoKey::BLANK_BOTTOM;
  _altoKeys[KEYBOARD_F4]                  = AltoKey::LOCK;
  _altoKeys[KEYBOARD_DELETE_OR_BACKSPACE] = AltoKey::BS;
  _altoKeys[KEYBOARD_TAB]                 = AltoKey::TAB;
  _altoKeys[KEYBOARD_SEMICOLON]           = AltoKey::SEMICOLON;
  _altoKeys[KEYBOARD_OPEN_BRACKET]        = AltoKey::LEFT_BRACKET;
  _altoKeys[KEYBOARD_CLOSE_BRACKET]       = AltoKey::RIGHT_BRACKET;
  _altoKeys[KEYBOARD_DOWN_ARROW]          = AltoKey::LF;
}

void HIDKeyCodes::addKeysetKeys() {
  _keysetKeys[KEYBOARD_F5] = KeysetKey::KEY_0;
  _keysetKeys[KEYBOARD_F6] = KeysetKey::KEY_1;
  _keysetKeys[KEYBOARD_F7] = KeysetKey::KEY_2;
  _keysetKeys[KEYBOARD_F8] = KeysetKey::KEY_3;
  _keysetKeys[KEYBOARD_F9] = KeysetKey::KEY_4;
}

bool HIDKeyCodes::isAltoKey(int usage) const {
  return _altoKeys.count(usage) != 0;
}

AltoKey HIDKeyCodes::altoKey(int usage) const {
  return _altoKeys.at(usage);
}

bool HIDKeyCodes::isKeysetKey(int usage) const {
  return _keysetKeys.count(usage) != 0;
}

KeysetKey HIDKeyCodes::keysetKey(int usage) const {
  return _keysetKeys.at(usage);
}

bool HIDKeyCodes::isCommand(int usage) const {
  return usage == KEYBOARD_LEFT_GUI || usage == KEYBOARD_RIGHT_GUI;
}
