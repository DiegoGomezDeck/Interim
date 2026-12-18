#ifndef MouseEventButtons_hpp
#define MouseEventButtons_hpp

#include "input/MouseButton.hpp"


class MouseEventButtons {
private:
  static const int MAIN      = 0;
  static const int AUXILIARY = 1;
  static const int SECONDARY = 2;
  static const int BUTTONS   = 3;

  MouseButton _pressed[BUTTONS];

  static MouseButton usualMouseButton(int button);

  static MouseButton chosenMouseButton(int button, bool optionKey);

public:
  MouseEventButtons();

  static bool isMouseButton(int button);

  MouseButton press(int button, bool optionKey);

  MouseButton release(int button);

};


#endif
