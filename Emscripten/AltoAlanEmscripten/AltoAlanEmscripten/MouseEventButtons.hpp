#ifndef MouseEventButtons_hpp
#define MouseEventButtons_hpp

#include "input/MouseButton.hpp"


class MouseEventButtons {
private:
  static const int MAIN      = 0;
  static const int AUXILIARY = 1;
  static const int SECONDARY = 2;

public:
  static bool isMouseButton(int button);

  static MouseButton mouseButton(int button);

};


#endif
