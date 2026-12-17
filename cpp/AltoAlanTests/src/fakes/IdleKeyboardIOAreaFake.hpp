#ifndef IdleKeyboardIOAreaFake_hpp
#define IdleKeyboardIOAreaFake_hpp

#include "memory/IOArea.hpp"


class IdleKeyboardIOAreaFake : public IOArea {
private:
  static const int            KBDAD          = 0177034;
  static const int            KEYBOARD_WORDS = 4;
  static const unsigned short IDLE_KEYS      = 0177777;
  static const unsigned short UNMAPPED       = 0;

public:
  unsigned short read(int address) const override {
    return address >= KBDAD && address < KBDAD + KEYBOARD_WORDS ? IDLE_KEYS : UNMAPPED;
  }

  void write(int address, unsigned short word) override {
  }
};


#endif
