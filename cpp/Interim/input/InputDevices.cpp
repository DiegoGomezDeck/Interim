#include "InputDevices.hpp"


InputDevices::InputDevices() :
  _keyboard(),
  _utilin(),
  _xbus(),
  _organKeyboard(),
  _mouse()
{
}

InputDevices::InputDevices(unsigned short utilinIdle) :
  _keyboard(),
  _utilin(utilinIdle),
  _xbus(),
  _organKeyboard(),
  _mouse()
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

AIMMouse* InputDevices::mouse() {
  return &_mouse;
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

void InputDevices::saveTo(SnapshotWriter* writer) const {
  _keyboard.saveTo(writer);
  _utilin.saveTo(writer);
  _mouse.saveTo(writer);
}

void InputDevices::restoreFrom(SnapshotReader* reader) {
  _keyboard.restoreFrom(reader);
  _utilin.restoreFrom(reader);
  _mouse.restoreFrom(reader);
}
