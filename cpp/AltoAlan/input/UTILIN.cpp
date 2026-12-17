#include "UTILIN.hpp"

#include "words/Word16.hpp"


UTILIN::UTILIN() :
  _depressed(0)
{
}

unsigned short UTILIN::maskOf(int bit) {
  return Word16::shiftRight(Word16::fromInt(Word16::SIGN_BIT), bit);
}

void UTILIN::depress(int bit) {
  _depressed = Word16::fromInt(_depressed | maskOf(bit));
}

void UTILIN::raise(int bit) {
  _depressed = Word16::fromInt(_depressed & ~maskOf(bit));
}

bool UTILIN::isUTILIN(int address) {
  return address >= ADDRESS && address < ADDRESS + ADDRESSES;
}

unsigned short UTILIN::read() const {
  return Word16::fromInt(IDLE & ~_depressed);
}

void UTILIN::pressButton(MouseButton button) {
  depress(FIRST_BUTTON_BIT + (int) button);
}

void UTILIN::releaseButton(MouseButton button) {
  raise(FIRST_BUTTON_BIT + (int) button);
}

void UTILIN::pressKeysetKey(KeysetKey key) {
  depress(FIRST_KEYSET_BIT + (int) key);
}

void UTILIN::releaseKeysetKey(KeysetKey key) {
  raise(FIRST_KEYSET_BIT + (int) key);
}
