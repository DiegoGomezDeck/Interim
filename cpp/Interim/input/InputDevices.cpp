#include "InputDevices.hpp"


InputDevices::InputDevices() :
  _keyboard(),
  _utilin(),
  _xbus(),
  _organKeyboard(),
  _mouseMotion()
{
}

InputDevices::InputDevices(unsigned short utilinIdle) :
  _keyboard(),
  _utilin(utilinIdle),
  _xbus(),
  _organKeyboard(),
  _mouseMotion()
{
}

unsigned short InputDevices::read(int address) const {
  if (Keyboard::isKBDAD(address)) {
    return _keyboard.read(address);
  }
  if (UTILIN::isUTILIN(address)) {
    return _utilin.read();
  }
  if (XBUS::isXBUS(address)) {
    return _xbus.read();
  }
  if (OrganKeyboard::isOrganKeyboard(address)) {
    return _organKeyboard.read();
  }
  return UNMAPPED;
}

void InputDevices::write(int address, unsigned short word) {
}

Mouse* InputDevices::mouse() {
  return &_mouseMotion;
}

void InputDevices::keyDown(AltoKey key) {
  _keyboard.press(key);
}

void InputDevices::keyUp(AltoKey key) {
  _keyboard.release(key);
}

void InputDevices::mouseButtonDown(MouseButton button) {
  _utilin.pressButton(button);
}

void InputDevices::mouseButtonUp(MouseButton button) {
  _utilin.releaseButton(button);
}

void InputDevices::keysetKeyDown(KeysetKey key) {
  _utilin.pressKeysetKey(key);
}

void InputDevices::keysetKeyUp(KeysetKey key) {
  _utilin.releaseKeysetKey(key);
}

void InputDevices::mouseMoved(int dx, int dy) {
  _mouseMotion.move(dx, dy);
}

void InputDevices::saveTo(SnapshotWriter* writer) const {
  _keyboard.saveTo(writer);
  _utilin.saveTo(writer);
  _mouseMotion.saveTo(writer);
}

void InputDevices::restoreFrom(SnapshotReader* reader) {
  _keyboard.restoreFrom(reader);
  _utilin.restoreFrom(reader);
  _mouseMotion.restoreFrom(reader);
}
