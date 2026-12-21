#include "InputPacer.hpp"


InputPacer::InputPacer(InputDevices* devices) :
  _devices(devices),
  _changes(),
  _holdCycles(HOLD_CYCLES),
  _heldCycles(HOLD_CYCLES)
{
  for (int key = 0; key < Keyboard::KEY_COUNT; key++) {
    _keysDown[key] = false;
  }
  for (int button = 0; button < MOUSE_BUTTONS; button++) {
    _mouseButtonsDown[button] = false;
  }
  for (int key = 0; key < KEYSET_KEYS; key++) {
    _keysetKeysDown[key] = false;
  }
}

bool InputPacer::isHolding() const {
  return _heldCycles < _holdCycles;
}

long long InputPacer::firstChangeHoldCycles() const {
  if (_changes.isFirstMouseButton()) {
    return MOUSE_BUTTON_HOLD_CYCLES;
  }
  return _changes.isFirstKeysetKey() ? KEYSET_KEY_HOLD_CYCLES : HOLD_CYCLES;
}

void InputPacer::applyFirstChange() {
  _holdCycles = firstChangeHoldCycles();
  _heldCycles = 0;
  _changes.applyFirstTo(_devices);
}

void InputPacer::applyDueChange() {
  if (_changes.isEmpty() || isHolding()) {
    return;
  }
  applyFirstChange();
}

void InputPacer::makeRoom() {
  if (_changes.isFull()) {
    applyFirstChange();
  }
}

void InputPacer::changeKey(AltoKey key, bool down) {
  if (_keysDown[(int) key] == down) {
    return;
  }
  _keysDown[(int) key] = down;
  makeRoom();
  _changes.addKey(key, down);
  applyDueChange();
}

void InputPacer::changeMouseButton(MouseButton button, bool down) {
  if (_mouseButtonsDown[(int) button] == down) {
    return;
  }
  _mouseButtonsDown[(int) button] = down;
  makeRoom();
  _changes.addMouseButton(button, down);
  applyDueChange();
}

void InputPacer::changeKeysetKey(KeysetKey key, bool down) {
  if (_keysetKeysDown[(int) key] == down) {
    return;
  }
  _keysetKeysDown[(int) key] = down;
  makeRoom();
  _changes.addKeysetKey(key, down);
  applyDueChange();
}

void InputPacer::keyDown(AltoKey key) {
  changeKey(key, true);
}

void InputPacer::keyUp(AltoKey key) {
  changeKey(key, false);
}

void InputPacer::mouseButtonDown(MouseButton button) {
  changeMouseButton(button, true);
}

void InputPacer::mouseButtonUp(MouseButton button) {
  changeMouseButton(button, false);
}

void InputPacer::keysetKeyDown(KeysetKey key) {
  changeKeysetKey(key, true);
}

void InputPacer::keysetKeyUp(KeysetKey key) {
  changeKeysetKey(key, false);
}

void InputPacer::releaseAll() {
  for (int key = 0; key < Keyboard::KEY_COUNT; key++) {
    keyUp((AltoKey) key);
  }
  for (int button = 0; button < MOUSE_BUTTONS; button++) {
    mouseButtonUp((MouseButton) button);
  }
  for (int key = 0; key < KEYSET_KEYS; key++) {
    keysetKeyUp((KeysetKey) key);
  }
}

void InputPacer::elapse(int cycles) {
  _heldCycles = _heldCycles + cycles;
  applyDueChange();
}

bool InputPacer::hasWaitingChanges() const {
  return !_changes.isEmpty();
}

bool InputPacer::isAnyKeyDown() const {
  for (int key = 0; key < Keyboard::KEY_COUNT; key++) {
    if (_keysDown[key]) {
      return true;
    }
  }
  return false;
}

void InputPacer::saveTo(SnapshotWriter* writer) const {
  _changes.saveTo(writer);
  writer->writeLong(_holdCycles);
  writer->writeLong(_heldCycles);
  for (int key = 0; key < Keyboard::KEY_COUNT; key++) {
    writer->writeBool(_keysDown[key]);
  }
  for (int button = 0; button < MOUSE_BUTTONS; button++) {
    writer->writeBool(_mouseButtonsDown[button]);
  }
  for (int key = 0; key < KEYSET_KEYS; key++) {
    writer->writeBool(_keysetKeysDown[key]);
  }
}

void InputPacer::restoreFrom(SnapshotReader* reader) {
  _changes.restoreFrom(reader);
  _holdCycles = reader->readLong();
  _heldCycles = reader->readLong();
  for (int key = 0; key < Keyboard::KEY_COUNT; key++) {
    _keysDown[key] = reader->readBool();
  }
  for (int button = 0; button < MOUSE_BUTTONS; button++) {
    _mouseButtonsDown[button] = reader->readBool();
  }
  for (int key = 0; key < KEYSET_KEYS; key++) {
    _keysetKeysDown[key] = reader->readBool();
  }
}
