#ifndef InputDevices_iPad_hpp
#define InputDevices_iPad_hpp

#include "AltoKeyListener.hpp"
#include "HIDKeyCodes.hpp"
#include "KeysetListener.hpp"
#include "MouseButtonListener.hpp"
#include "PacedInput.hpp"
#include "input/MouseButton.hpp"

#include <set>
#include <string>


class InputDevices_iPad : public AltoKeyListener, public KeysetListener, public MouseButtonListener {
private:
  static const int LEFT_OPTION  = 0xE2;
  static const int RIGHT_OPTION = 0xE6;

  PacedInput* const _input;
  const HIDKeyCodes _codes;
  std::set<int>     _optionsDown;
  std::set<int>     _commandsDown;
  MouseButton       _leftButton;
  double            _owedX;
  double            _owedY;

  static bool isOption(int usage);

  static int takeWholePoints(double* owed);

public:
  explicit InputDevices_iPad(PacedInput* input);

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

  void leftButtonDown();

  void leftButtonUp();

  void paste(const std::string& text);

};


#endif
