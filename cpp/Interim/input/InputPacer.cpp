#include "InputPacer.hpp"


InputPacer::InputPacer(InputDevices* devices) :
  _devices(devices),
  _changes(),
  _keySettling(),
  _holdCycles(HOLD_CYCLES),
  _heldCycles(HOLD_CYCLES),
  _noObserver(),
  _observer(&_noObserver)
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

void InputPacer::connect(InputObserver* observer) {
  _observer = observer;
}

bool InputPacer::isHolding() const {
  return _heldCycles < _holdCycles;
}

void InputPacer::applyFirstChange() {
  _holdCycles = _changes.firstHoldCycles();
  _heldCycles = 0;
  _changes.settleFirstIn(&_keySettling);
  _changes.applyFirstTo(_devices);
}

void InputPacer::applyDueChange() {
  if (_changes.isEmpty() || isHolding() || !_changes.isFirstReadyIn(_keySettling)) {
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
  _observer->inputArrived();
  makeRoom();
  _changes.addKey(key, down);
  applyDueChange();
}

void InputPacer::changeMouseButton(MouseButton button, bool down) {
  if (_mouseButtonsDown[(int) button] == down) {
    return;
  }
  _mouseButtonsDown[(int) button] = down;
  _observer->inputArrived();
  makeRoom();
  _changes.addMouseButton(button, down);
  applyDueChange();
}

void InputPacer::changeKeysetKey(KeysetKey key, bool down) {
  if (_keysetKeysDown[(int) key] == down) {
    return;
  }
  _keysetKeysDown[(int) key] = down;
  _observer->inputArrived();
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

void InputPacer::mouseButtonClicked(MouseButton button) {
  if (_mouseButtonsDown[(int) button]) {
    return;
  }
  mouseButtonDown(button);
  mouseButtonUp(button);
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
  const long long heldCycles = _heldCycles + cycles;
  _heldCycles                = heldCycles < _holdCycles ? heldCycles : _holdCycles;
  _keySettling.elapse(cycles);
  applyDueChange();
}

bool InputPacer::hasWaitingChanges() const {
  return !_changes.isEmpty();
}

bool InputPacer::isAtRest() const {
  return _changes.isEmpty() && !isHolding() && _keySettling.isAtRest();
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
  writer->openSection("changes");
  _changes.saveTo(writer);
  writer->closeSection();
  writer->openSection("key settling");
  _keySettling.saveTo(writer);
  writer->closeSection();
  writer->writeLong("holdCycles", _holdCycles);
  writer->writeLong("heldCycles", _heldCycles);
  writer->openBlock("keysDown");
  for (int key = 0; key < Keyboard::KEY_COUNT; key++) {
    writer->appendBool(_keysDown[key]);
  }
  writer->closeBlock();
  writer->openBlock("mouseButtonsDown");
  for (int button = 0; button < MOUSE_BUTTONS; button++) {
    writer->appendBool(_mouseButtonsDown[button]);
  }
  writer->closeBlock();
  writer->openBlock("keysetKeysDown");
  for (int key = 0; key < KEYSET_KEYS; key++) {
    writer->appendBool(_keysetKeysDown[key]);
  }
  writer->closeBlock();
}

void InputPacer::restoreFrom(SnapshotReader* reader) {
  reader->openSection("changes");
  _changes.restoreFrom(reader);
  reader->closeSection();
  reader->openSection("key settling");
  _keySettling.restoreFrom(reader);
  reader->closeSection();
  _holdCycles = reader->readLong("holdCycles", _holdCycles);
  _heldCycles = reader->readLong("heldCycles", _heldCycles);
  reader->openBlock("keysDown", Keyboard::KEY_COUNT);
  for (int key = 0; key < Keyboard::KEY_COUNT; key++) {
    _keysDown[key] = reader->nextBool(_keysDown[key]);
  }
  reader->closeBlock();
  reader->openBlock("mouseButtonsDown", MOUSE_BUTTONS);
  for (int button = 0; button < MOUSE_BUTTONS; button++) {
    _mouseButtonsDown[button] = reader->nextBool(_mouseButtonsDown[button]);
  }
  reader->closeBlock();
  reader->openBlock("keysetKeysDown", KEYSET_KEYS);
  for (int key = 0; key < KEYSET_KEYS; key++) {
    _keysetKeysDown[key] = reader->nextBool(_keysetKeysDown[key]);
  }
  reader->closeBlock();
}
