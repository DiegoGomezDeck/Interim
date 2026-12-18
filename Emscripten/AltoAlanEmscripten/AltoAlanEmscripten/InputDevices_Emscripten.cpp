#include "InputDevices_Emscripten.hpp"

#include "MouseEventButtons.hpp"

#include <emscripten/val.h>

using emscripten::val;


static EM_BOOL InputDevices_Emscripten_onKeyEvent(int eventType, const EmscriptenKeyboardEvent* event, void* userData) {
  return ((InputDevices_Emscripten*) userData)->onKeyEvent(eventType, event);
}

static EM_BOOL InputDevices_Emscripten_onMouseEvent(int eventType, const EmscriptenMouseEvent* event, void* userData) {
  return ((InputDevices_Emscripten*) userData)->onMouseEvent(eventType, event);
}

InputDevices_Emscripten::InputDevices_Emscripten(const std::string& canvasID, InputDevices* devices) :
  _canvasSelector("#" + canvasID),
  _pacer(devices),
  _codes()
{
  val canvas = val::global("document").call<val>("getElementById", canvasID);
  canvas.set("tabIndex", 0);
  canvas.call<void>("setAttribute", std::string("oncontextmenu"), std::string("return false"));
  listen(this);
}

InputDevices_Emscripten::~InputDevices_Emscripten() {
  listen(NULL);
}

void InputDevices_Emscripten::listen(void* listener) {
  const char* const      canvas     = _canvasSelector.c_str();
  const bool             useCapture = true;
  em_key_callback_func   onKey      = listener == NULL ? NULL : InputDevices_Emscripten_onKeyEvent;
  em_mouse_callback_func onMouse    = listener == NULL ? NULL : InputDevices_Emscripten_onMouseEvent;
  emscripten_set_keydown_callback(canvas, listener, useCapture, onKey);
  emscripten_set_keyup_callback(canvas, listener, useCapture, onKey);
  emscripten_set_mousedown_callback(canvas, listener, useCapture, onMouse);
  emscripten_set_mousemove_callback(canvas, listener, useCapture, onMouse);
  emscripten_set_mouseup_callback(EMSCRIPTEN_EVENT_TARGET_WINDOW, listener, useCapture, onMouse);
}

EM_BOOL InputDevices_Emscripten::onKeyEvent(int eventType, const EmscriptenKeyboardEvent* event) {
  if (eventType == EMSCRIPTEN_EVENT_KEYDOWN) {
    return keyDown(event->code);
  }
  return keyUp(event->code);
}

bool InputDevices_Emscripten::keyDown(const std::string& code) {
  if (_codes.isAltoKey(code)) {
    _pacer.keyDown(_codes.altoKey(code));
    return true;
  }
  if (_codes.isKeysetKey(code)) {
    _pacer.keysetKeyDown(_codes.keysetKey(code));
    return true;
  }
  return false;
}

bool InputDevices_Emscripten::keyUp(const std::string& code) {
  if (_codes.isAltoKey(code)) {
    _pacer.keyUp(_codes.altoKey(code));
    return true;
  }
  if (_codes.isKeysetKey(code)) {
    _pacer.keysetKeyUp(_codes.keysetKey(code));
    return true;
  }
  return false;
}

EM_BOOL InputDevices_Emscripten::onMouseEvent(int eventType, const EmscriptenMouseEvent* event) {
  if (eventType == EMSCRIPTEN_EVENT_MOUSEMOVE) {
    _pacer.mouseMoved(event->movementX, event->movementY);
    return true;
  }
  if (eventType == EMSCRIPTEN_EVENT_MOUSEDOWN) {
    return mouseDown(event->button);
  }
  return mouseUp(event->button);
}

bool InputDevices_Emscripten::mouseDown(int button) {
  if (!MouseEventButtons::isMouseButton(button)) {
    return false;
  }
  _pacer.mouseButtonDown(MouseEventButtons::mouseButton(button));
  return true;
}

bool InputDevices_Emscripten::mouseUp(int button) {
  if (!MouseEventButtons::isMouseButton(button)) {
    return false;
  }
  _pacer.mouseButtonUp(MouseEventButtons::mouseButton(button));
  return true;
}

void InputDevices_Emscripten::elapse(int cycles) {
  _pacer.elapse(cycles);
}
