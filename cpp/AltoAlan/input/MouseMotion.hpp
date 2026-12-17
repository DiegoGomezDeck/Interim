#ifndef MouseMotion_hpp
#define MouseMotion_hpp

#include "cpu/Mouse.hpp"
#include "input/MouseMovement.hpp"
#include "input/MouseMoves.hpp"


class MouseMotion : public Mouse {
private:
  static const int NO_MOTION = 0;

  MouseMoves    _moves;
  MouseMovement _currentMove;
  bool          _yTurn;
  int           _pollCounter;

  void startNextMove();

  bool isStepDue() const;

  int alternateStep();

  int step();

public:
  MouseMotion();

  void move(int dx, int dy);

  int readMouse();

};


#endif
