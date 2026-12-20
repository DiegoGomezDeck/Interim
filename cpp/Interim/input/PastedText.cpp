#include "PastedText.hpp"


PastedText::PastedText() :
  _characters(),
  _ring(CAPACITY),
  _afterCarriageReturn(false)
{
}

bool PastedText::isEmpty() const {
  return _ring.isEmpty();
}

void PastedText::add(int character) {
  const bool lineFeedAfterCarriageReturn = _afterCarriageReturn && character == LINE_FEED;
  _afterCarriageReturn                   = character == CARRIAGE_RETURN;
  if (lineFeedAfterCarriageReturn || _ring.isFull() || !_characters.isTypable(character)) {
    return;
  }
  addKeystroke(_characters.keyOf(character), _characters.isShifted(character));
}

void PastedText::addKeystroke(AltoKey key, bool shifted) {
  const int last = _ring.addSlot();
  _keys[last]    = key;
  _shifted[last] = shifted;
}

void PastedText::typeOn(InputPacer* pacer) {
  if (isEmpty() || pacer->hasWaitingChanges() || pacer->isAnyKeyDown()) {
    return;
  }
  typeFirstOn(pacer);
  _ring.removeFirst();
}

void PastedText::typeFirstOn(InputPacer* pacer) const {
  const int     first   = _ring.firstSlot();
  const AltoKey key     = _keys[first];
  const bool    shifted = _shifted[first];
  if (shifted) {
    pacer->keyDown(SHIFT);
  }
  pacer->keyDown(key);
  pacer->keyUp(key);
  if (shifted) {
    pacer->keyUp(SHIFT);
  }
}

void PastedText::saveTo(SnapshotWriter* writer) const {
  writer->writeInt(_ring.count());
  for (int index = 0; index < _ring.count(); index++) {
    const int slot = _ring.slot(index);
    writer->writeInt((int) _keys[slot]);
    writer->writeBool(_shifted[slot]);
  }
  writer->writeBool(_afterCarriageReturn);
}

void PastedText::restoreFrom(SnapshotReader* reader) {
  _ring.clear();
  const int count = reader->readInt();
  for (int index = 0; index < count; index++) {
    const AltoKey key = (AltoKey) reader->readInt();
    addKeystroke(key, reader->readBool());
  }
  _afterCarriageReturn = reader->readBool();
}
