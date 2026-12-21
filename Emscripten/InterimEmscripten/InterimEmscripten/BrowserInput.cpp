#include "BrowserInput.hpp"


BrowserInput::BrowserInput(RoomFocus* focus, bool applePlatform) :
  _focus(focus),
  _codes(),
  _buttons(),
  _pasteShortcut(applePlatform)
{
}

bool BrowserInput::isPaste(const std::string& key, bool ctrlKey, bool metaKey) const {
  return _pasteShortcut.isPaste(key, ctrlKey, metaKey);
}

bool BrowserInput::keyDown(const std::string& code) {
  if (_codes.isAltoKey(code)) {
    _focus->input()->pacer()->keyDown(_codes.altoKey(code));
    return true;
  }
  if (_codes.isKeysetKey(code)) {
    _focus->input()->pacer()->keysetKeyDown(_codes.keysetKey(code));
    return true;
  }
  return false;
}

bool BrowserInput::keyUp(const std::string& code) {
  if (_codes.isAltoKey(code)) {
    _focus->input()->pacer()->keyUp(_codes.altoKey(code));
    return true;
  }
  if (_codes.isKeysetKey(code)) {
    _focus->input()->pacer()->keysetKeyUp(_codes.keysetKey(code));
    return true;
  }
  return false;
}

bool BrowserInput::mouseDown(int button, bool optionKey) {
  if (!MouseEventButtons::isMouseButton(button)) {
    return false;
  }
  _focus->input()->pacer()->mouseButtonDown(_buttons.press(button, optionKey));
  return true;
}

bool BrowserInput::mouseUp(int button) {
  if (!MouseEventButtons::isMouseButton(button)) {
    return false;
  }
  _focus->input()->pacer()->mouseButtonUp(_buttons.release(button));
  return true;
}

void BrowserInput::mouseMoved(int dx, int dy) {
  _focus->input()->mouseMoved(dx, dy);
}

void BrowserInput::paste(const std::string& text) {
  _focus->input()->paste(text);
}
