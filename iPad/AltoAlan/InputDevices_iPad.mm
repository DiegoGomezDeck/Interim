#import "InputDevices_iPad.hpp"


InputDevices_iPad::InputDevices_iPad(PacedInput* input) :
  _input(input),
  _codes()
{
}

bool InputDevices_iPad::keyDown(int usage) {
  if (_codes.isAltoKey(usage)) {
    _input->pacer()->keyDown(_codes.altoKey(usage));
    return true;
  }
  if (_codes.isKeysetKey(usage)) {
    _input->pacer()->keysetKeyDown(_codes.keysetKey(usage));
    return true;
  }
  return false;
}

bool InputDevices_iPad::keyUp(int usage) {
  if (_codes.isAltoKey(usage)) {
    _input->pacer()->keyUp(_codes.altoKey(usage));
    return true;
  }
  if (_codes.isKeysetKey(usage)) {
    _input->pacer()->keysetKeyUp(_codes.keysetKey(usage));
    return true;
  }
  return false;
}
