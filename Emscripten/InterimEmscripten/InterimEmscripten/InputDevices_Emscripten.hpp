#ifndef InputDevices_Emscripten_hpp
#define InputDevices_Emscripten_hpp

#include "BrowserInput.hpp"
#include "panels/PagePoint.hpp"
#include "room/RoomFocus.hpp"

#include <emscripten/html5.h>
#include <emscripten/val.h>

#include <string>


class InputDevices_Emscripten {
private:
  const std::string     _canvasSelector;
  BrowserInput          _input;
  const emscripten::val _pasteListener;

  void listen(void* listener);

  void listenForPaste(const char* method) const;

  PagePoint altoPointOf(const EmscriptenTouchPoint& touch) const;

  void onTouch(int eventType, const EmscriptenTouchPoint& touch, double millis);

public:
  InputDevices_Emscripten(const std::string& canvasID, RoomFocus* focus);

  ~InputDevices_Emscripten();

  EM_BOOL onKeyEvent(int eventType, const EmscriptenKeyboardEvent* event);

  EM_BOOL onMouseEvent(int eventType, const EmscriptenMouseEvent* event);

  EM_BOOL onTouchEvent(int eventType, const EmscriptenTouchEvent* event);

  void mouseButtonDown(int button);

  void mouseButtonUp(int button);

  void paste(const std::string& text);

};


#endif
