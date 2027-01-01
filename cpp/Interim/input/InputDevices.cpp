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

Keyboard* InputDevices::keyboard() {
  return &_keyboard;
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
  writer->openSection("keyboard");
  _keyboard.saveTo(writer);
  writer->closeSection();
  writer->openSection("UTILIN");
  _utilin.saveTo(writer);
  writer->closeSection();
  writer->openSection("mouse");
  _mouse.saveTo(writer);
  writer->closeSection();
}

void InputDevices::restoreFrom(SnapshotReader* reader) {
  reader->openSection("keyboard");
  _keyboard.restoreFrom(reader);
  reader->closeSection();
  reader->openSection("UTILIN");
  _utilin.restoreFrom(reader);
  reader->closeSection();
  reader->openSection("mouse");
  _mouse.restoreFrom(reader);
  reader->closeSection();
}
