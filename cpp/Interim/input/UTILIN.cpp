#include "UTILIN.hpp"

#include "words/Word16.hpp"


UTILIN::UTILIN() :
  _idle(IDLE),
  _depressed(0)
{
}

UTILIN::UTILIN(unsigned short idle) :
  _idle(idle),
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
  return address >= ADDRESS && address < ADDRESS + WORDS;
}

unsigned short UTILIN::read() const {
  return Word16::fromInt(_idle & ~_depressed);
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

void UTILIN::saveTo(SnapshotWriter* writer) const {
  writer->writeWord("depressed", _depressed);
}

void UTILIN::restoreFrom(SnapshotReader* reader) {
  _depressed = reader->readWord("depressed", _depressed);
}
