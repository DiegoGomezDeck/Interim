#ifndef InputDevices_Emscripten_hpp
#define InputDevices_Emscripten_hpp

#include "KeyboardEventCodes.hpp"
#include "MouseEventButtons.hpp"
#include "PasteShortcut.hpp"
#include "input/InputDevices.hpp"
#include "input/InputPacer.hpp"
#include "input/PastedText.hpp"

#include <emscripten/html5.h>
#include <emscripten/val.h>

#include <string>


class InputDevices_Emscripten {
private:
  const std::string        _canvasSelector;
  InputPacer               _pacer;
  PastedText               _pastedText;
  const KeyboardEventCodes _codes;
  MouseEventButtons        _buttons;
  const PasteShortcut      _pasteShortcut;
  const emscripten::val    _pasteListener;

  void listen(void* listener);

  void listenForPaste(const char* method) const;

  bool keyDown(const std::string& code);

  bool keyUp(const std::string& code);

  bool mouseDown(int button, bool optionKey);

  bool mouseUp(int button);

public:
  InputDevices_Emscripten(const std::string& canvasID, InputDevices* devices);

  ~InputDevices_Emscripten();

  EM_BOOL onKeyEvent(int eventType, const EmscriptenKeyboardEvent* event);

  EM_BOOL onMouseEvent(int eventType, const EmscriptenMouseEvent* event);

  void elapse(int cycles);

  void paste(const std::string& text);

};


#endif
