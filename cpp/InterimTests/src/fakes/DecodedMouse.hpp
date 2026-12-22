#ifndef DecodedMouse_hpp
#define DecodedMouse_hpp

#include "cpu/Mouse.hpp"


class DecodedMouse : public Mouse {
private:
  static const int CODES = 9;

  Mouse* const _mouse;
  int          _reads[CODES];

public:
  explicit DecodedMouse(Mouse* mouse) :
    _mouse(mouse),
    _reads()
  {
  }

  int readMouse() override {
    const int code = _mouse->readMouse();
    _reads[code]++;
    return code;
  }

  int diagonals() const {
    return _reads[4] + _reads[5] + _reads[7] + _reads[8];
  }

  int xCounts() const {
    return _reads[6] + _reads[7] + _reads[8] - _reads[3] - _reads[4] - _reads[5];
  }

  int yCounts() const {
    return _reads[2] + _reads[5] + _reads[8] - _reads[1] - _reads[4] - _reads[7];
  }

};


#endif
