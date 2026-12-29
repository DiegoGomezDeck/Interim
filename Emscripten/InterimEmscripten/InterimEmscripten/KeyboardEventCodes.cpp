#include "KeyboardEventCodes.hpp"


KeyboardEventCodes::KeyboardEventCodes() {
  addLetters();
  addDigits();
  addOthers();
  addKeysetKeys();
}

void KeyboardEventCodes::addLetters() {
  for (char letter = 'A'; letter <= 'Z'; letter++) {
    _usages[std::string("Key") + letter] = HIDKeyCodes::KEYBOARD_A + letter - 'A';
  }
}

void KeyboardEventCodes::addDigits() {
  for (char digit = '1'; digit <= '9'; digit++) {
    _usages[std::string("Digit") + digit] = HIDKeyCodes::KEYBOARD_1 + digit - '1';
  }
  _usages["Digit0"] = HIDKeyCodes::KEYBOARD_0;
}

void KeyboardEventCodes::addOthers() {
  _usages["Space"]         = HIDKeyCodes::KEYBOARD_SPACEBAR;
  _usages["Period"]        = HIDKeyCodes::KEYBOARD_PERIOD;
  _usages["Comma"]         = HIDKeyCodes::KEYBOARD_COMMA;
  _usages["Quote"]         = HIDKeyCodes::KEYBOARD_QUOTE;
  _usages["Backslash"]     = HIDKeyCodes::KEYBOARD_BACKSLASH;
  _usages["IntlBackslash"] = HIDKeyCodes::KEYBOARD_NON_US_BACKSLASH;
  _usages["Slash"]         = HIDKeyCodes::KEYBOARD_SLASH;
  _usages["Equal"]         = HIDKeyCodes::KEYBOARD_EQUAL_SIGN;
  _usages["Minus"]         = HIDKeyCodes::KEYBOARD_HYPHEN;
  _usages["Escape"]        = HIDKeyCodes::KEYBOARD_ESCAPE;
  _usages["Delete"]        = HIDKeyCodes::KEYBOARD_DELETE_FORWARD;
  _usages["ArrowLeft"]     = HIDKeyCodes::KEYBOARD_LEFT_ARROW;
  _usages["ShiftLeft"]     = HIDKeyCodes::KEYBOARD_LEFT_SHIFT;
  _usages["ShiftRight"]    = HIDKeyCodes::KEYBOARD_RIGHT_SHIFT;
  _usages["ControlLeft"]   = HIDKeyCodes::KEYBOARD_LEFT_CONTROL;
  _usages["ControlRight"]  = HIDKeyCodes::KEYBOARD_RIGHT_CONTROL;
  _usages["Enter"]         = HIDKeyCodes::KEYBOARD_RETURN_OR_ENTER;
  _usages["F1"]            = HIDKeyCodes::KEYBOARD_F1;
  _usages["F2"]            = HIDKeyCodes::KEYBOARD_F2;
  _usages["F3"]            = HIDKeyCodes::KEYBOARD_F3;
  _usages["F4"]            = HIDKeyCodes::KEYBOARD_F4;
  _usages["Backspace"]     = HIDKeyCodes::KEYBOARD_DELETE_OR_BACKSPACE;
  _usages["Tab"]           = HIDKeyCodes::KEYBOARD_TAB;
  _usages["Semicolon"]     = HIDKeyCodes::KEYBOARD_SEMICOLON;
  _usages["BracketLeft"]   = HIDKeyCodes::KEYBOARD_OPEN_BRACKET;
  _usages["BracketRight"]  = HIDKeyCodes::KEYBOARD_CLOSE_BRACKET;
  _usages["ArrowDown"]     = HIDKeyCodes::KEYBOARD_DOWN_ARROW;
}

void KeyboardEventCodes::addKeysetKeys() {
  _usages["F5"] = HIDKeyCodes::KEYBOARD_F5;
  _usages["F6"] = HIDKeyCodes::KEYBOARD_F6;
  _usages["F7"] = HIDKeyCodes::KEYBOARD_F7;
  _usages["F8"] = HIDKeyCodes::KEYBOARD_F8;
  _usages["F9"] = HIDKeyCodes::KEYBOARD_F9;
}

int KeyboardEventCodes::usageOf(const std::string& code) const {
  const auto usage = _usages.find(code);
  return usage == _usages.end() ? UNKNOWN : usage->second;
}

bool KeyboardEventCodes::isAltoKey(const std::string& code) const {
  return _keys.isAltoKey(usageOf(code));
}

AltoKey KeyboardEventCodes::altoKey(const std::string& code) const {
  return _keys.altoKey(usageOf(code));
}

bool KeyboardEventCodes::isKeysetKey(const std::string& code) const {
  return _keys.isKeysetKey(usageOf(code));
}

KeysetKey KeyboardEventCodes::keysetKey(const std::string& code) const {
  return _keys.keysetKey(usageOf(code));
}
