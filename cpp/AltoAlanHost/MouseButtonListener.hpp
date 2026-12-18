#ifndef MouseButtonListener_hpp
#define MouseButtonListener_hpp

#include "input/MouseButton.hpp"


class MouseButtonListener {
public:
  virtual ~MouseButtonListener() {
  }

  virtual void mouseButtonDown(MouseButton button) = 0;

  virtual void mouseButtonUp(MouseButton button) = 0;

};


#endif
