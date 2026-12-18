#include "InputPacer.hpp"


InputPacer::InputPacer(InputDevices* devices) :
  _devices(devices),
  _changes(),
  _heldCycles(HOLD_CYCLES)
{
}

bool InputPacer::isHolding() const {
  return _heldCycles < HOLD_CYCLES;
}

void InputPacer::applyDueChange() {
  if (_changes.isEmpty() || isHolding()) {
    return;
  }
  _changes.applyFirstTo(_devices);
  _heldCycles = 0;
}

void InputPacer::keyDown(AltoKey key) {
  _changes.addKey(key, true);
  applyDueChange();
}

void InputPacer::keyUp(AltoKey key) {
  _changes.addKey(key, false);
  applyDueChange();
}

void InputPacer::elapse(int cycles) {
  _heldCycles = _heldCycles + cycles;
  applyDueChange();
}
