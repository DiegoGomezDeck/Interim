#include "InputChanges.hpp"

#include "words/Word16.hpp"


InputChanges::InputChanges() :
  _ring(CAPACITY)
{
}

bool InputChanges::isEmpty() const {
  return _ring.isEmpty();
}

bool InputChanges::isFull() const {
  return _ring.isFull();
}

long long InputChanges::firstHoldCycles() const {
  const InputChangeKind kind = _kinds[_ring.firstSlot()];
  if (kind == InputChangeKind::MOUSE_BUTTON) {
    return MOUSE_BUTTON_HOLD_CYCLES;
  }
  return kind == InputChangeKind::KEYSET_KEY ? KEYSET_KEY_HOLD_CYCLES : KEY_HOLD_CYCLES;
}

bool InputChanges::isFirstAKey() const {
  return _kinds[_ring.firstSlot()] == InputChangeKind::KEY;
}

bool InputChanges::isFirstReadyIn(const KeySettling& settling) const {
  return !isFirstAKey() || settling.isReadyFor(_keys[_ring.firstSlot()]);
}

void InputChanges::settleFirstIn(KeySettling* settling) const {
  if (isFirstAKey()) {
    settling->keyChanged(_keys[_ring.firstSlot()]);
  }
}

int InputChanges::addSlot(InputChangeKind kind, bool down) {
  const int last = _ring.addSlot();
  _kinds[last]   = kind;
  _downs[last]   = down;
  return last;
}

void InputChanges::addKey(AltoKey key, bool down) {
  _keys[addSlot(InputChangeKind::KEY, down)] = key;
}

void InputChanges::addMouseButton(MouseButton button, bool down) {
  _mouseButtons[addSlot(InputChangeKind::MOUSE_BUTTON, down)] = button;
}

void InputChanges::addKeysetKey(KeysetKey key, bool down) {
  _keysetKeys[addSlot(InputChangeKind::KEYSET_KEY, down)] = key;
}

void InputChanges::applyKeyTo(InputDevices* devices) const {
  const int first = _ring.firstSlot();
  if (_downs[first]) {
    devices->keyDown(_keys[first]);
    return;
  }
  devices->keyUp(_keys[first]);
}

void InputChanges::applyMouseButtonTo(InputDevices* devices) const {
  const int first = _ring.firstSlot();
  if (_downs[first]) {
    devices->mouseButtonDown(_mouseButtons[first]);
    return;
  }
  devices->mouseButtonUp(_mouseButtons[first]);
}

void InputChanges::applyKeysetKeyTo(InputDevices* devices) const {
  const int first = _ring.firstSlot();
  if (_downs[first]) {
    devices->keysetKeyDown(_keysetKeys[first]);
    return;
  }
  devices->keysetKeyUp(_keysetKeys[first]);
}

void InputChanges::applyFirstTo(InputDevices* devices) {
  const InputChangeKind kind = _kinds[_ring.firstSlot()];
  if (kind == InputChangeKind::KEY) {
    applyKeyTo(devices);
  } else if (kind == InputChangeKind::MOUSE_BUTTON) {
    applyMouseButtonTo(devices);
  } else {
    applyKeysetKeyTo(devices);
  }
  _ring.removeFirst();
}

int InputChanges::changedAt(int slot) const {
  if (_kinds[slot] == InputChangeKind::KEY) {
    return (int) _keys[slot];
  }
  if (_kinds[slot] == InputChangeKind::MOUSE_BUTTON) {
    return (int) _mouseButtons[slot];
  }
  return (int) _keysetKeys[slot];
}

void InputChanges::addChange(InputChangeKind kind, bool down, int changed) {
  if (kind == InputChangeKind::KEY) {
    addKey((AltoKey) changed, down);
  } else if (kind == InputChangeKind::MOUSE_BUTTON) {
    addMouseButton((MouseButton) changed, down);
  } else {
    addKeysetKey((KeysetKey) changed, down);
  }
}

void InputChanges::saveTo(SnapshotWriter* writer) const {
  writer->writeInt("count", _ring.count());
  writer->openBlock("changes");
  for (int index = 0; index < _ring.count(); index++) {
    const int slot = _ring.slot(index);
    writer->appendWord(Word16::fromInt((int) _kinds[slot]));
    writer->appendBool(_downs[slot]);
    writer->appendWord(Word16::fromInt(changedAt(slot)));
  }
  writer->closeBlock();
}

void InputChanges::restoreFrom(SnapshotReader* reader) {
  if (!reader->has("changes")) {
    return;
  }
  _ring.clear();
  const int count = reader->readInt("count", 0);
  reader->openBlock("changes", CHANGE_WORDS * count);
  for (int index = 0; index < count; index++) {
    const int  kind = reader->nextWord(0);
    const bool down = reader->nextBool(false);
    addChange((InputChangeKind) kind, down, reader->nextWord(0));
  }
  reader->closeBlock();
}
