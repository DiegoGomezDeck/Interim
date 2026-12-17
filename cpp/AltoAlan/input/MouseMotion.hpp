#ifndef MouseMotion_hpp
#define MouseMotion_hpp

#include "cpu/Mouse.hpp"
#include "input/MouseMoves.hpp"


class MouseMotion : public Mouse {
private:
  static const int NO_MOTION = 0;
  static const int Y_MINUS   = 1;
  static const int Y_PLUS    = 2;
  static const int X_MINUS   = 3;
  static const int X_PLUS    = 6;

  MouseMoves _moves;
  int        _dx;
  int        _dy;
  bool       _yTurn;

  bool isStill() const;

  void startNextMove();

  bool isDiagonal() const;

  int alternateStep();

  int stepX();

  int stepY();

public:
  MouseMotion();

  void move(int dx, int dy);

  int readMouse();

};


#endif
