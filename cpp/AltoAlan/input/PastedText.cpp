#include "PastedText.hpp"


PastedText::PastedText() :
  _characters(),
  _first(0),
  _count(0),
  _afterCarriageReturn(false)
{
}

int PastedText::slot(int index) const {
  return (_first + index) % CAPACITY;
}

bool PastedText::isEmpty() const {
  return _count == 0;
}

bool PastedText::isFull() const {
  return _count == CAPACITY;
}

void PastedText::add(int character) {
  const bool lineFeedAfterCarriageReturn = _afterCarriageReturn && character == LINE_FEED;
  _afterCarriageReturn                   = character == CARRIAGE_RETURN;
  if (lineFeedAfterCarriageReturn || isFull() || !_characters.isTypable(character)) {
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
