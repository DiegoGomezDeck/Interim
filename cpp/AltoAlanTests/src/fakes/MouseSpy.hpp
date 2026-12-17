#ifndef MouseSpy_hpp
#define MouseSpy_hpp

#include "cpu/Mouse.hpp"


class MouseSpy : public Mouse {
private:
  const int _motion;
  int       _reads;

public:
  explicit MouseSpy(int motion) :
  _motion(motion),
  _reads(0)
  {
  }

  int reads() const {
    return _reads;
  }

  int readMouse() override {
    _reads++;
    return _motion;
  }
};


#endif
