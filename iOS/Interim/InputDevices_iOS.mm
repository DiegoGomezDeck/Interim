#import "InputDevices_iOS.hpp"


InputDevices_iOS::InputDevices_iOS(PacedInput* input) :
  _input(input),
  _codes(),
  _optionsDown(),
  _commandsDown(),
  _leftButton(MouseButton::RED),
  _owedX(0),
  _owedY(0)
{
}

bool InputDevices_iOS::isOption(int usage) {
  return usage == LEFT_OPTION || usage == RIGHT_OPTION;
}

bool InputDevices_iOS::keyDown(int usage) {
  if (isOption(usage)) {
    _optionsDown.insert(usage);
  }
  if (_codes.isCommand(usage)) {
    _commandsDown.insert(usage);
  }
  if (!_commandsDown.empty()) {
    return false;
  }
  if (_codes.isAltoKey(usage)) {
    altoKeyDown(_codes.altoKey(usage));
    return true;
  }
  if (_codes.isKeysetKey(usage)) {
    keysetKeyDown(_codes.keysetKey(usage));
    return true;
  }
  return false;
}

bool InputDevices_iOS::keyUp(int usage) {
  _optionsDown.erase(usage);
  _commandsDown.erase(usage);
  if (_codes.isAltoKey(usage)) {
    altoKeyUp(_codes.altoKey(usage));
    return true;
  }
  if (_codes.isKeysetKey(usage)) {
    keysetKeyUp(_codes.keysetKey(usage));
    return true;
  }
  return false;
}

void InputDevices_iOS::altoKeyDown(AltoKey key) {
  _input->pacer()->keyDown(key);
}

void InputDevices_iOS::altoKeyUp(AltoKey key) {
  _input->pacer()->keyUp(key);
}

void InputDevices_iOS::keysetKeyDown(KeysetKey key) {
  _input->pacer()->keysetKeyDown(key);
}

void InputDevices_iOS::keysetKeyUp(KeysetKey key) {
  _input->pacer()->keysetKeyUp(key);
}

int InputDevices_iOS::takeWholePoints(double* owed) {
  const int wholePoints = (int) *owed;
  *owed -= wholePoints;
  return wholePoints;
}

void InputDevices_iOS::mouseMoved(double dx, double dy) {
  _owedX += dx;
  _owedY += dy;
}

bool InputDevices_iOS::hasMotion() const {
  return (int) _owedX != 0 || (int) _owedY != 0;
}

void InputDevices_iOS::handOverMotion() {
  const int x = takeWholePoints(&_owedX);
  const int y = takeWholePoints(&_owedY);
  if (x != 0 || y != 0) {
    _input->pacer()->mouseMoved(x, y);
  }
}

void InputDevices_iOS::mouseButtonDown(MouseButton button) {
  _input->pacer()->mouseButtonDown(button);
}

void InputDevices_iOS::mouseButtonUp(MouseButton button) {
  _input->pacer()->mouseButtonUp(button);
}

void InputDevices_iOS::leftButtonDown() {
  _leftButton = _optionsDown.empty() ? MouseButton::RED : MouseButton::YELLOW;
  mouseButtonDown(_leftButton);
}

void InputDevices_iOS::leftButtonUp() {
  mouseButtonUp(_leftButton);
}

void InputDevices_iOS::paste(const std::string& text) {
  _input->paste(text);
}
