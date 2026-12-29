#ifndef RoomInput_hpp
#define RoomInput_hpp

#include "input/HIDKeyCodes.hpp"
#include "input/MouseButton.hpp"
#include "input/MouseEventButtons.hpp"
#include "panels/AltoKeyListener.hpp"
#include "panels/KeysetListener.hpp"
#include "panels/MouseButtonListener.hpp"
#include "room/RoomFocus.hpp"
#include "room/RoomLock.hpp"

#include <map>
#include <string>


class RoomInput : public AltoKeyListener, public KeysetListener, public MouseButtonListener {
private:
  static const int LEFT_OPTION  = 0xE2;
  static const int RIGHT_OPTION = 0xE6;

  RoomFocus* const    _focus;
  RoomLock* const     _lock;
  const HIDKeyCodes   _codes;
  std::map<int, bool> _optionsDown;
  std::map<int, bool> _commandsDown;
  MouseEventButtons   _buttons;
  double              _owedX;
  double              _owedY;

  static bool isOption(int usage);

public:
  RoomInput(RoomFocus* focus, RoomLock* lock);

  bool keyDown(int usage);

  bool keyUp(int usage);

  void altoKeyDown(AltoKey key) override;

  void altoKeyUp(AltoKey key) override;

  void keysetKeyDown(KeysetKey key) override;

  void keysetKeyUp(KeysetKey key) override;

  void mouseMoved(double dx, double dy);

  bool hasMotion() const;

  void handOverMotion();

  void mouseButtonDown(MouseButton button) override;

  void mouseButtonUp(MouseButton button) override;

  void mouseButtonClicked(MouseButton button);

  void buttonDown(int button);

  void buttonUp(int button);

  void leftButtonDown();

  void leftButtonUp();

  void paste(const std::string& text);

  void releaseAll();

};


#endif
