#ifndef MouseMovement_hpp
#define MouseMovement_hpp


class MouseMovement {
private:
  static const int Y_MINUS = 1;
  static const int Y_PLUS  = 2;
  static const int X_MINUS = 3;
  static const int X_PLUS  = 6;

  int _xSteps;
  int _ySteps;
  int _dx;
  int _dy;

  static int sign(int value);

  static int magnitude(int value);

public:
  MouseMovement();

  void start(int dx, int dy);

  bool isDone() const;

  bool isDiagonal() const;

  bool movesX() const;

  bool movesY() const;

  int stepX();

  int stepY();

};


#endif
