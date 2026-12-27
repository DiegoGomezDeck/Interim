#ifndef BrowserInput_hpp
#define BrowserInput_hpp

#include "KeyboardEventCodes.hpp"
#include "PasteShortcut.hpp"
#include "input/MouseEventButtons.hpp"
#include "input/Trackpad.hpp"
#include "input/TrackpadListener.hpp"
#include "panels/PagePoint.hpp"
#include "room/RoomFocus.hpp"

#include <string>


class BrowserInput : private TrackpadListener {
private:
  RoomFocus* const         _focus;
  const KeyboardEventCodes _codes;
  MouseEventButtons        _buttons;
  const PasteShortcut      _pasteShortcut;
  Trackpad                 _trackpad;

  void trackpadMoved(int dx, int dy) override;

  void trackpadTapped(int fingers) override;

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

  void modifiersSeen(bool shiftKey, bool ctrlKey);

  void releaseAll();

  void touchBegan(int finger, const PagePoint& place, double millis);

  void touchMoved(int finger, const PagePoint& place, double millis);

  void touchEnded(int finger, double millis);

  void touchCancelled(int finger);

  void paste(const std::string& text);

};


#endif
