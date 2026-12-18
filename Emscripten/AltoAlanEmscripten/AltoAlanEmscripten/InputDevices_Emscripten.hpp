#ifndef InputDevices_Emscripten_hpp
#define InputDevices_Emscripten_hpp

#include "KeyboardEventCodes.hpp"
#include "input/InputDevices.hpp"
#include "input/InputPacer.hpp"

#include <emscripten/html5.h>

#include <string>


class InputDevices_Emscripten {
private:
  const std::string        _canvasSelector;
  InputPacer               _pacer;
  const KeyboardEventCodes _codes;

  void listen(void* listener);

  bool keyDown(const std::string& code);

  bool keyUp(const std::string& code);

  bool mouseDown(int button);

  bool mouseUp(int button);

public:
  InputDevices_Emscripten(const std::string& canvasID, InputDevices* devices);

  ~InputDevices_Emscripten();

  EM_BOOL onKeyEvent(int eventType, const EmscriptenKeyboardEvent* event);

  EM_BOOL onMouseEvent(int eventType, const EmscriptenMouseEvent* event);

  void elapse(int cycles);

};


#endif
