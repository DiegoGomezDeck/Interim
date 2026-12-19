#include "InputChanges.hpp"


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

bool InputChanges::isFirstMouseButton() const {
  return _kinds[_ring.firstSlot()] == InputChangeKind::MOUSE_BUTTON;
}

bool InputChanges::isFirstKeysetKey() const {
  return _kinds[_ring.firstSlot()] == InputChangeKind::KEYSET_KEY;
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
  }
  if (kind == InputChangeKind::MOUSE_BUTTON) {
    applyMouseButtonTo(devices);
  }
  if (kind == InputChangeKind::KEYSET_KEY) {
    applyKeysetKeyTo(devices);
  }
  _ring.removeFirst();
}
