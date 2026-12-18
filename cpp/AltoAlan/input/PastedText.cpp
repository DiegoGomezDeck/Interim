#include "PastedText.hpp"


PastedText::PastedText() :
  _characters(),
  _first(0),
  _count(0)
{
}

int PastedText::slot(int index) const {
  return (_first + index) % CAPACITY;
}

bool PastedText::isEmpty() const {
  return _count == 0;
}

void PastedText::add(int character) {
  if (!_characters.isTypable(character)) {
    return;
  }
  addKeystroke(_characters.keyOf(character), _characters.isShifted(character));
}

void PastedText::addKeystroke(AltoKey key, bool shifted) {
  const int last = slot(_count);
  _keys[last]    = key;
  _shifted[last] = shifted;
  _count++;
}

void PastedText::typeOn(InputPacer* pacer) {
  if (isEmpty() || pacer->hasWaitingChanges() || pacer->isAnyKeyDown()) {
    return;
  }
  typeFirstOn(pacer);
  removeFirst();
}

void PastedText::typeFirstOn(InputPacer* pacer) const {
  const AltoKey key     = _keys[_first];
  const bool    shifted = _shifted[_first];
  if (shifted) {
    pacer->keyDown(SHIFT);
  }
  pacer->keyDown(key);
  pacer->keyUp(key);
  if (shifted) {
    pacer->keyUp(SHIFT);
  }
}

void PastedText::removeFirst() {
  _first = slot(1);
  _count--;
}
