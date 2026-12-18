#include "InputChanges.hpp"


InputChanges::InputChanges() :
  _first(0),
  _count(0)
{
}

int InputChanges::slot(int index) const {
  return (_first + index) % CAPACITY;
}

bool InputChanges::isEmpty() const {
  return _count == 0;
}

bool InputChanges::isFull() const {
  return _count == CAPACITY;
}

bool InputChanges::isFirstMouseButton() const {
  return _kinds[_first] == InputChangeKind::MOUSE_BUTTON;
}

bool InputChanges::isFirstKeysetKey() const {
  return _kinds[_first] == InputChangeKind::KEYSET_KEY;
}

int InputChanges::addSlot(InputChangeKind kind, bool down) {
  const int last = slot(_count);
  _kinds[last]   = kind;
  _downs[last]   = down;
  _count++;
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

void InputChanges::removeFirst() {
  _first = slot(1);
  _count--;
}

void InputChanges::applyKeyTo(InputDevices* devices) const {
  if (_downs[_first]) {
    devices->keyDown(_keys[_first]);
    return;
  }
  devices->keyUp(_keys[_first]);
}

void InputChanges::applyMouseButtonTo(InputDevices* devices) const {
  if (_downs[_first]) {
    devices->mouseButtonDown(_mouseButtons[_first]);
    return;
  }
  devices->mouseButtonUp(_mouseButtons[_first]);
}

void InputChanges::applyKeysetKeyTo(InputDevices* devices) const {
  if (_downs[_first]) {
    devices->keysetKeyDown(_keysetKeys[_first]);
    return;
  }
  devices->keysetKeyUp(_keysetKeys[_first]);
}

void InputChanges::applyFirstTo(InputDevices* devices) {
  const InputChangeKind kind = _kinds[_first];
  if (kind == InputChangeKind::KEY) {
    applyKeyTo(devices);
  }
  if (kind == InputChangeKind::MOUSE_BUTTON) {
    applyMouseButtonTo(devices);
  }
  if (kind == InputChangeKind::KEYSET_KEY) {
    applyKeysetKeyTo(devices);
  }
  removeFirst();
}
