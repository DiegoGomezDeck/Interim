#include "PastedText.hpp"

#include "words/Word16.hpp"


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
  writer->writeInt("count", _ring.count());
  writer->openBlock("keystrokes");
  for (int index = 0; index < _ring.count(); index++) {
    const int slot = _ring.slot(index);
    writer->appendWord(Word16::fromInt((int) _keys[slot]));
    writer->appendBool(_shifted[slot]);
  }
  writer->closeBlock();
  writer->writeBool("afterCarriageReturn", _afterCarriageReturn);
}

void PastedText::restoreFrom(SnapshotReader* reader) {
  if (reader->has("keystrokes")) {
    restoreKeystrokesFrom(reader);
  }
  _afterCarriageReturn = reader->readBool("afterCarriageReturn", _afterCarriageReturn);
}

void PastedText::restoreKeystrokesFrom(SnapshotReader* reader) {
  _ring.clear();
  const int count = reader->readInt("count", 0);
  reader->openBlock("keystrokes", KEYSTROKE_WORDS * count);
  for (int index = 0; index < count; index++) {
    const int key = reader->nextWord(0);
    addKeystroke((AltoKey) key, reader->nextBool(false));
  }
  reader->closeBlock();
}
