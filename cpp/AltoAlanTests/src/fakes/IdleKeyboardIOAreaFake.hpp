#ifndef IdleKeyboardIOAreaFake_hpp
#define IdleKeyboardIOAreaFake_hpp

#include "memory/IOArea.hpp"


class IdleKeyboardIOAreaFake : public IOArea {
private:
  static const int            UTILIN         = 0177030;
  static const int            UTILIN_WORDS   = 4;
  static const int            KBDAD          = 0177034;
  static const int            KEYBOARD_WORDS = 4;
  static const unsigned short IDLE_KEYS      = 0177777;
  static const unsigned short UNMAPPED       = 0;

  static bool isIn(int address, int first, int words) {
    return address >= first && address < first + words;
  }

public:
  unsigned short read(int address) const override {
    return isIn(address, UTILIN, UTILIN_WORDS) || isIn(address, KBDAD, KEYBOARD_WORDS) ? IDLE_KEYS : UNMAPPED;
  }

  void write(int address, unsigned short word) override {
  }
};


#endif
