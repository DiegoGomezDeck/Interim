#include "KeySettling.hpp"

#include "words/Conversions.hpp"
#include "words/Word16.hpp"


KeySettling::KeySettling() :
  _cycles(0),
  _keysSettledAt(0),
  _modifiersSettledAt(0)
{
  for (int key = 0; key < Keyboard::KEY_COUNT; key++) {
    _settledAt[key] = 0;
  }
}

bool KeySettling::isModifier(AltoKey key) {
  return key == AltoKey::SHIFT_LEFT || key == AltoKey::SHIFT_RIGHT || key == AltoKey::CTRL || key == AltoKey::LOCK;
}

void KeySettling::keyChanged(AltoKey key) {
  settleAt(key, _cycles + SETTLED_CYCLES);
}

void KeySettling::settleAt(AltoKey key, long long cycle) {
  _settledAt[(int) key] = cycle;
  if (cycle > _keysSettledAt) {
    _keysSettledAt = cycle;
  }
  if (isModifier(key) && cycle > _modifiersSettledAt) {
    _modifiersSettledAt = cycle;
  }
}

bool KeySettling::isReadyFor(AltoKey key) const {
  if (isModifier(key)) {
    return isAtRest();
  }
  return _cycles >= _settledAt[(int) key] && _cycles >= _modifiersSettledAt;
}

bool KeySettling::isAtRest() const {
  return _cycles >= _keysSettledAt;
}

void KeySettling::elapse(int cycles) {
  _cycles += cycles;
}

int KeySettling::settlingCycles(int key) const {
  const long long cycles = _settledAt[key] - _cycles;
  return cycles > 0 ? Conversions::lowIntOf(cycles) : 0;
}

void KeySettling::saveTo(SnapshotWriter* writer) const {
  writer->openBlock("settlingCycles");
  for (int key = 0; key < Keyboard::KEY_COUNT; key++) {
    const int cycles = settlingCycles(key);
    writer->appendWord(Word16::fromInt(cycles / Word16::MODULUS));
    writer->appendWord(Word16::fromInt(cycles % Word16::MODULUS));
  }
  writer->closeBlock();
}

void KeySettling::restoreFrom(SnapshotReader* reader) {
  _keysSettledAt      = _cycles;
  _modifiersSettledAt = _cycles;
  reader->openBlock("settlingCycles", SETTLING_WORDS * Keyboard::KEY_COUNT);
  for (int key = 0; key < Keyboard::KEY_COUNT; key++) {
    const int high = reader->nextWord(0);
    const int low  = reader->nextWord(0);
    settleAt((AltoKey) key, _cycles + (long long) high * Word16::MODULUS + low);
  }
  reader->closeBlock();
}
