#include "RoomInput.hpp"

#include "SharedConversions.hpp"

#include <mutex>


RoomInput::RoomInput(RoomFocus* focus, RoomLock* lock) :
  _focus(focus),
  _lock(lock),
  _codes(),
  _optionsDown(),
  _commandsDown(),
  _buttons(),
  _owedX(0),
  _owedY(0)
{
}

bool RoomInput::isOption(int usage) {
  return usage == LEFT_OPTION || usage == RIGHT_OPTION;
}

bool RoomInput::keyDown(int usage) {
  if (isOption(usage)) {
    _optionsDown[usage] = true;
  }
  if (_codes.isCommand(usage)) {
    _commandsDown[usage] = true;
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

bool RoomInput::keyUp(int usage) {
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

void RoomInput::altoKeyDown(AltoKey key) {
  const std::lock_guard<RoomLock> locked(*_lock);
  _focus->input()->pacer()->keyDown(key);
}

void RoomInput::altoKeyUp(AltoKey key) {
  const std::lock_guard<RoomLock> locked(*_lock);
  _focus->input()->pacer()->keyUp(key);
}

void RoomInput::keysetKeyDown(KeysetKey key) {
  const std::lock_guard<RoomLock> locked(*_lock);
  _focus->input()->pacer()->keysetKeyDown(key);
}

void RoomInput::keysetKeyUp(KeysetKey key) {
  const std::lock_guard<RoomLock> locked(*_lock);
  _focus->input()->pacer()->keysetKeyUp(key);
}

void RoomInput::mouseMoved(double dx, double dy) {
  _owedX += dx;
  _owedY += dy;
}

bool RoomInput::hasMotion() const {
  return SharedConversions::truncated(_owedX) != 0 || SharedConversions::truncated(_owedY) != 0;
}

void RoomInput::handOverMotion() {
  const int x = SharedConversions::truncated(_owedX);
  const int y = SharedConversions::truncated(_owedY);
  _owedX -= x;
  _owedY -= y;
  if (x != 0 || y != 0) {
    const std::lock_guard<RoomLock> locked(*_lock);
    _focus->input()->mouseMoved(x, y);
  }
}

void RoomInput::mouseButtonDown(MouseButton button) {
  const std::lock_guard<RoomLock> locked(*_lock);
  _focus->input()->pacer()->mouseButtonDown(button);
}

void RoomInput::mouseButtonUp(MouseButton button) {
  const std::lock_guard<RoomLock> locked(*_lock);
  _focus->input()->pacer()->mouseButtonUp(button);
}

void RoomInput::mouseButtonClicked(MouseButton button) {
  const std::lock_guard<RoomLock> locked(*_lock);
  _focus->input()->pacer()->mouseButtonClicked(button);
}

void RoomInput::buttonDown(int button) {
  if (MouseEventButtons::isMouseButton(button)) {
    mouseButtonDown(_buttons.press(button, !_optionsDown.empty()));
  }
}

void RoomInput::buttonUp(int button) {
  if (MouseEventButtons::isMouseButton(button)) {
    mouseButtonUp(_buttons.release(button));
  }
}

void RoomInput::leftButtonDown() {
  buttonDown(MouseEventButtons::MAIN);
}

void RoomInput::leftButtonUp() {
  buttonUp(MouseEventButtons::MAIN);
}

void RoomInput::paste(const std::string& text) {
  const std::lock_guard<RoomLock> locked(*_lock);
  _focus->paste(text);
}

void RoomInput::releaseAll() {
  _optionsDown.clear();
  _commandsDown.clear();
  const std::lock_guard<RoomLock> locked(*_lock);
  _focus->input()->pacer()->releaseAll();
}
