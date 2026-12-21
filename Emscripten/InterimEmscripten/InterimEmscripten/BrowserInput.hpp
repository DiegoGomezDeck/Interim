#ifndef BrowserInput_hpp
#define BrowserInput_hpp

#include "KeyboardEventCodes.hpp"
#include "PasteShortcut.hpp"
#include "input/MouseEventButtons.hpp"
#include "room/RoomFocus.hpp"

#include <string>


class BrowserInput {
private:
  RoomFocus* const         _focus;
  const KeyboardEventCodes _codes;
  MouseEventButtons        _buttons;
  const PasteShortcut      _pasteShortcut;

public:
  BrowserInput(RoomFocus* focus, bool applePlatform);

  BrowserInput(const BrowserInput&) = delete;

  BrowserInput& operator=(const BrowserInput&) = delete;

  bool isPaste(const std::string& key, bool ctrlKey, bool metaKey) const;

  bool keyDown(const std::string& code);

  bool keyUp(const std::string& code);

  bool mouseDown(int button, bool optionKey);

  bool mouseUp(int button);

  void mouseMoved(int dx, int dy);

  void paste(const std::string& text);

};


#endif
