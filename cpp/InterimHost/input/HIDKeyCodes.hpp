#ifndef HIDKeyCodes_hpp
#define HIDKeyCodes_hpp

#include "input/AltoKey.hpp"
#include "input/KeysetKey.hpp"

#include <map>


class HIDKeyCodes {
private:
  static constexpr int KEYBOARD_A                   = 0x04;
  static constexpr int KEYBOARD_1                   = 0x1E;
  static constexpr int KEYBOARD_0                   = 0x27;
  static constexpr int KEYBOARD_RETURN_OR_ENTER     = 0x28;
  static constexpr int KEYBOARD_ESCAPE              = 0x29;
  static constexpr int KEYBOARD_DELETE_OR_BACKSPACE = 0x2A;
  static constexpr int KEYBOARD_TAB                 = 0x2B;
  static constexpr int KEYBOARD_SPACEBAR            = 0x2C;
  static constexpr int KEYBOARD_HYPHEN              = 0x2D;
  static constexpr int KEYBOARD_EQUAL_SIGN          = 0x2E;
  static constexpr int KEYBOARD_OPEN_BRACKET        = 0x2F;
  static constexpr int KEYBOARD_CLOSE_BRACKET       = 0x30;
  static constexpr int KEYBOARD_BACKSLASH           = 0x31;
  static constexpr int KEYBOARD_SEMICOLON           = 0x33;
  static constexpr int KEYBOARD_QUOTE               = 0x34;
  static constexpr int KEYBOARD_COMMA               = 0x36;
  static constexpr int KEYBOARD_PERIOD              = 0x37;
  static constexpr int KEYBOARD_SLASH               = 0x38;
  static constexpr int KEYBOARD_F1                  = 0x3A;
  static constexpr int KEYBOARD_F2                  = 0x3B;
  static constexpr int KEYBOARD_F3                  = 0x3C;
  static constexpr int KEYBOARD_F4                  = 0x3D;
  static constexpr int KEYBOARD_F5                  = 0x3E;
  static constexpr int KEYBOARD_F6                  = 0x3F;
  static constexpr int KEYBOARD_F7                  = 0x40;
  static constexpr int KEYBOARD_F8                  = 0x41;
  static constexpr int KEYBOARD_F9                  = 0x42;
  static constexpr int KEYBOARD_DELETE_FORWARD      = 0x4C;
  static constexpr int KEYBOARD_LEFT_ARROW          = 0x50;
  static constexpr int KEYBOARD_DOWN_ARROW          = 0x51;
  static constexpr int KEYBOARD_NON_US_BACKSLASH    = 0x64;
  static constexpr int KEYBOARD_LEFT_CONTROL        = 0xE0;
  static constexpr int KEYBOARD_LEFT_SHIFT          = 0xE1;
  static constexpr int KEYBOARD_LEFT_GUI            = 0xE3;
  static constexpr int KEYBOARD_RIGHT_CONTROL       = 0xE4;
  static constexpr int KEYBOARD_RIGHT_SHIFT         = 0xE5;
  static constexpr int KEYBOARD_RIGHT_GUI           = 0xE7;

  std::map<int, AltoKey>   _altoKeys;
  std::map<int, KeysetKey> _keysetKeys;

  void addLetters();

  void addDigits();

  void addOthers();

  void addKeysetKeys();

public:
  HIDKeyCodes();

  bool isAltoKey(int usage) const;

  AltoKey altoKey(int usage) const;

  bool isKeysetKey(int usage) const;

  KeysetKey keysetKey(int usage) const;

  bool isCommand(int usage) const;

};


#endif
