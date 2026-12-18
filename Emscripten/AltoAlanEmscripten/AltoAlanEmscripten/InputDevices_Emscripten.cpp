#include "InputDevices_Emscripten.hpp"

#include "MouseEventButtons.hpp"

#include <emscripten/em_js.h>
#include <emscripten/emscripten.h>
#include <emscripten/val.h>

using emscripten::EM_VAL;
using emscripten::val;


extern "C" void InputDevices_Emscripten_paste(InputDevices_Emscripten* input, EM_VAL text);

extern "C" EMSCRIPTEN_KEEPALIVE void InputDevices_Emscripten_paste(InputDevices_Emscripten* input, EM_VAL text) {
  input->paste(val::take_ownership(text).as<std::string>());
}

EM_JS_DEPS(InputDevices_Emscripten, "$Emval");

EM_JS(EM_VAL, InputDevices_Emscripten_paster, (InputDevices_Emscripten* input), {
  return Emval.toHandle(event => {
    event.preventDefault();
    _InputDevices_Emscripten_paste(input, Emval.toHandle(event.clipboardData.getData("text/plain")));
  });
});

static bool isApplePlatform() {
  return PasteShortcut::isApplePlatform(val::global("navigator")["platform"].as<std::string>());
}

static val canvasOf(const std::string& canvasID) {
  return val::global("document").call<val>("getElementById", canvasID);
}

static EM_BOOL InputDevices_Emscripten_onKeyEvent(int eventType, const EmscriptenKeyboardEvent* event, void* userData) {
  return ((InputDevices_Emscripten*) userData)->onKeyEvent(eventType, event);
}

static EM_BOOL InputDevices_Emscripten_onMouseEvent(int eventType, const EmscriptenMouseEvent* event, void* userData) {
  return ((InputDevices_Emscripten*) userData)->onMouseEvent(eventType, event);
}

InputDevices_Emscripten::InputDevices_Emscripten(const std::string& canvasID, InputDevices* devices) :
  _canvasSelector("#" + canvasID),
  _pacer(devices),
  _pastedText(),
  _codes(),
  _pasteShortcut(isApplePlatform()),
  _pasteListener(val::take_ownership(InputDevices_Emscripten_paster(this)))
{
  val canvas = canvasOf(canvasID);
  canvas.set("tabIndex", 0);
  canvas.call<void>("setAttribute", std::string("oncontextmenu"), std::string("return false"));
  listen(this);
  listenForPaste("addEventListener");
}

InputDevices_Emscripten::~InputDevices_Emscripten() {
  listenForPaste("removeEventListener");
  listen(NULL);
}

void InputDevices_Emscripten::listenForPaste(const char* method) const {
  val::global("document").call<val>("querySelector", _canvasSelector).call<void>(method, std::string("paste"), _pasteListener);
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
  if (eventType == EMSCRIPTEN_EVENT_KEYDOWN && _pasteShortcut.isPaste(event->key, event->ctrlKey, event->metaKey)) {
    return false;
  }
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
  _pastedText.typeOn(&_pacer);
}

void InputDevices_Emscripten::paste(const std::string& text) {
  for (const char character : text) {
    _pastedText.add((unsigned char) character);
  }
}
