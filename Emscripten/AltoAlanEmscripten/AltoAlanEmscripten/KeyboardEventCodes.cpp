#include "KeyboardEventCodes.hpp"


KeyboardEventCodes::KeyboardEventCodes() {
  addLetters();
  addDigits();
  addOthers();
  addKeysetKeys();
}

void KeyboardEventCodes::addLetters() {
  _altoKeys["KeyA"] = AltoKey::A;
  _altoKeys["KeyB"] = AltoKey::B;
  _altoKeys["KeyC"] = AltoKey::C;
  _altoKeys["KeyD"] = AltoKey::D;
  _altoKeys["KeyE"] = AltoKey::E;
  _altoKeys["KeyF"] = AltoKey::F;
  _altoKeys["KeyG"] = AltoKey::G;
  _altoKeys["KeyH"] = AltoKey::H;
  _altoKeys["KeyI"] = AltoKey::I;
  _altoKeys["KeyJ"] = AltoKey::J;
  _altoKeys["KeyK"] = AltoKey::K;
  _altoKeys["KeyL"] = AltoKey::L;
  _altoKeys["KeyM"] = AltoKey::M;
  _altoKeys["KeyN"] = AltoKey::N;
  _altoKeys["KeyO"] = AltoKey::O;
  _altoKeys["KeyP"] = AltoKey::P;
  _altoKeys["KeyQ"] = AltoKey::Q;
  _altoKeys["KeyR"] = AltoKey::R;
  _altoKeys["KeyS"] = AltoKey::S;
  _altoKeys["KeyT"] = AltoKey::T;
  _altoKeys["KeyU"] = AltoKey::U;
  _altoKeys["KeyV"] = AltoKey::V;
  _altoKeys["KeyW"] = AltoKey::W;
  _altoKeys["KeyX"] = AltoKey::X;
  _altoKeys["KeyY"] = AltoKey::Y;
  _altoKeys["KeyZ"] = AltoKey::Z;
}

void KeyboardEventCodes::addDigits() {
  _altoKeys["Digit0"] = AltoKey::DIGIT_0;
  _altoKeys["Digit1"] = AltoKey::DIGIT_1;
  _altoKeys["Digit2"] = AltoKey::DIGIT_2;
  _altoKeys["Digit3"] = AltoKey::DIGIT_3;
  _altoKeys["Digit4"] = AltoKey::DIGIT_4;
  _altoKeys["Digit5"] = AltoKey::DIGIT_5;
  _altoKeys["Digit6"] = AltoKey::DIGIT_6;
  _altoKeys["Digit7"] = AltoKey::DIGIT_7;
  _altoKeys["Digit8"] = AltoKey::DIGIT_8;
  _altoKeys["Digit9"] = AltoKey::DIGIT_9;
}

void KeyboardEventCodes::addOthers() {
  _altoKeys["Space"]         = AltoKey::SPACE;
  _altoKeys["Period"]        = AltoKey::PERIOD;
  _altoKeys["Comma"]         = AltoKey::COMMA;
  _altoKeys["Quote"]         = AltoKey::QUOTE;
  _altoKeys["Backslash"]     = AltoKey::BACKSLASH;
  _altoKeys["IntlBackslash"] = AltoKey::BACKSLASH;
  _altoKeys["Slash"]         = AltoKey::SLASH;
  _altoKeys["Equal"]         = AltoKey::PLUS;
  _altoKeys["Minus"]         = AltoKey::MINUS;
  _altoKeys["Escape"]        = AltoKey::ESC;
  _altoKeys["Delete"]        = AltoKey::DEL;
  _altoKeys["ArrowLeft"]     = AltoKey::ARROW;
  _altoKeys["ShiftLeft"]     = AltoKey::SHIFT_LEFT;
  _altoKeys["ShiftRight"]    = AltoKey::SHIFT_RIGHT;
  _altoKeys["ControlLeft"]   = AltoKey::CTRL;
  _altoKeys["ControlRight"]  = AltoKey::CTRL;
  _altoKeys["Enter"]         = AltoKey::RETURN;
  _altoKeys["F1"]            = AltoKey::BLANK_TOP;
  _altoKeys["F2"]            = AltoKey::BLANK_MIDDLE;
  _altoKeys["F3"]            = AltoKey::BLANK_BOTTOM;
  _altoKeys["F4"]            = AltoKey::LOCK;
  _altoKeys["Backspace"]     = AltoKey::BS;
  _altoKeys["Tab"]           = AltoKey::TAB;
  _altoKeys["Semicolon"]     = AltoKey::SEMICOLON;
  _altoKeys["BracketLeft"]   = AltoKey::LEFT_BRACKET;
  _altoKeys["BracketRight"]  = AltoKey::RIGHT_BRACKET;
  _altoKeys["ArrowDown"]     = AltoKey::LF;
}

void KeyboardEventCodes::addKeysetKeys() {
  _keysetKeys["F5"] = KeysetKey::KEY_0;
  _keysetKeys["F6"] = KeysetKey::KEY_1;
  _keysetKeys["F7"] = KeysetKey::KEY_2;
  _keysetKeys["F8"] = KeysetKey::KEY_3;
  _keysetKeys["F9"] = KeysetKey::KEY_4;
}

bool KeyboardEventCodes::isAltoKey(const std::string& code) const {
  return _altoKeys.count(code) != 0;
}

AltoKey KeyboardEventCodes::altoKey(const std::string& code) const {
  return _altoKeys.at(code);
}

bool KeyboardEventCodes::isKeysetKey(const std::string& code) const {
  return _keysetKeys.count(code) != 0;
}

KeysetKey KeyboardEventCodes::keysetKey(const std::string& code) const {
  return _keysetKeys.at(code);
}
