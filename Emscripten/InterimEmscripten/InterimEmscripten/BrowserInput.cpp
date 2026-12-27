#include "BrowserInput.hpp"

#include "input/FingerTap.hpp"

#include <optional>


BrowserInput::BrowserInput(RoomFocus* focus, bool applePlatform) :
  _focus(focus),
  _codes(),
  _buttons(),
  _pasteShortcut(applePlatform),
  _trackpad(this)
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

void BrowserInput::modifiersSeen(bool shiftKey, bool ctrlKey) {
  InputPacer* const pacer = _focus->input()->pacer();
  if (!shiftKey) {
    pacer->keyUp(AltoKey::SHIFT_LEFT);
    pacer->keyUp(AltoKey::SHIFT_RIGHT);
  }
  if (!ctrlKey) {
    pacer->keyUp(AltoKey::CTRL);
  }
}

void BrowserInput::releaseAll() {
  _focus->input()->pacer()->releaseAll();
}

void BrowserInput::touchBegan(int finger, const PagePoint& place, double millis) {
  _trackpad.began(finger, place, millis);
}

void BrowserInput::touchMoved(int finger, const PagePoint& place, double millis) {
  _trackpad.moved(finger, place, millis);
}

void BrowserInput::touchEnded(int finger, double millis) {
  _trackpad.ended(finger, millis);
}

void BrowserInput::touchCancelled(int finger) {
  _trackpad.cancelled(finger);
}

void BrowserInput::trackpadMoved(int dx, int dy) {
  mouseMoved(dx, dy);
}

void BrowserInput::trackpadTapped(int fingers) {
  const std::optional<MouseButton> button = FingerTap::buttonOf(fingers);
  if (button.has_value()) {
    _focus->input()->pacer()->mouseButtonClicked(*button);
  }
}

void BrowserInput::paste(const std::string& text) {
  _focus->input()->paste(text);
}
