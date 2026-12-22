#include "InputDevices_Emscripten.hpp"

#include "PasteShortcut.hpp"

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

static EM_BOOL InputDevices_Emscripten_onTouchEvent(int eventType, const EmscriptenTouchEvent* event, void* userData) {
  return ((InputDevices_Emscripten*) userData)->onTouchEvent(eventType, event);
}

InputDevices_Emscripten::InputDevices_Emscripten(const std::string& canvasID, RoomFocus* focus) :
  _canvasSelector("#" + canvasID),
  _input(focus, isApplePlatform()),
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
  em_touch_callback_func onTouch    = listener == NULL ? NULL : InputDevices_Emscripten_onTouchEvent;
  emscripten_set_keydown_callback(canvas, listener, useCapture, onKey);
  emscripten_set_keyup_callback(canvas, listener, useCapture, onKey);
  emscripten_set_mousedown_callback(canvas, listener, useCapture, onMouse);
  emscripten_set_mousemove_callback(canvas, listener, useCapture, onMouse);
  emscripten_set_mouseup_callback(EMSCRIPTEN_EVENT_TARGET_WINDOW, listener, useCapture, onMouse);
  emscripten_set_touchstart_callback(canvas, listener, useCapture, onTouch);
  emscripten_set_touchmove_callback(canvas, listener, useCapture, onTouch);
  emscripten_set_touchend_callback(canvas, listener, useCapture, onTouch);
  emscripten_set_touchcancel_callback(canvas, listener, useCapture, onTouch);
}

EM_BOOL InputDevices_Emscripten::onKeyEvent(int eventType, const EmscriptenKeyboardEvent* event) {
  if (eventType == EMSCRIPTEN_EVENT_KEYDOWN && _input.isPaste(event->key, event->ctrlKey, event->metaKey)) {
    return false;
  }
  if (eventType == EMSCRIPTEN_EVENT_KEYDOWN) {
    return _input.keyDown(event->code);
  }
  return _input.keyUp(event->code);
}

EM_BOOL InputDevices_Emscripten::onMouseEvent(int eventType, const EmscriptenMouseEvent* event) {
  if (eventType == EMSCRIPTEN_EVENT_MOUSEMOVE) {
    _input.mouseMoved(event->movementX, event->movementY);
    return true;
  }
  if (eventType == EMSCRIPTEN_EVENT_MOUSEDOWN) {
    return _input.mouseDown(event->button, event->altKey);
  }
  return _input.mouseUp(event->button);
}

EM_BOOL InputDevices_Emscripten::onTouchEvent(int eventType, const EmscriptenTouchEvent* event) {
  for (int index = 0; index < event->numTouches; index++) {
    if (event->touches[index].isChanged) {
      onTouch(eventType, event->touches[index], event->timestamp);
    }
  }
  return true;
}

void InputDevices_Emscripten::onTouch(int eventType, const EmscriptenTouchPoint& touch, double millis) {
  if (eventType == EMSCRIPTEN_EVENT_TOUCHSTART) {
    _input.touchBegan(touch.identifier, altoPointOf(touch), millis);
  }
  else if (eventType == EMSCRIPTEN_EVENT_TOUCHMOVE) {
    _input.touchMoved(touch.identifier, altoPointOf(touch), millis);
  }
  else if (eventType == EMSCRIPTEN_EVENT_TOUCHEND) {
    _input.touchEnded(touch.identifier, millis);
  }
  else {
    _input.touchCancelled(touch.identifier);
  }
}

PagePoint InputDevices_Emscripten::altoPointOf(const EmscriptenTouchPoint& touch) const {
  const val    canvas      = val::global("document").call<val>("querySelector", _canvasSelector);
  const double altoPerPage = canvas["width"].as<double>() / canvas["clientWidth"].as<double>();
  return PagePoint(touch.targetX * altoPerPage, touch.targetY * altoPerPage);
}

void InputDevices_Emscripten::mouseButtonDown(int button) {
  const bool optionKey = false;
  _input.mouseDown(button, optionKey);
}

void InputDevices_Emscripten::mouseButtonUp(int button) {
  _input.mouseUp(button);
}

void InputDevices_Emscripten::paste(const std::string& text) {
  _input.paste(text);
}
