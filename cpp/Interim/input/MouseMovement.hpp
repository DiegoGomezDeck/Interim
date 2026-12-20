#ifndef MouseMovement_hpp
#define MouseMovement_hpp

#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"


class MouseMovement {
private:
  static const int Y_MINUS = 1;
  static const int Y_PLUS  = 2;
  static const int X_MINUS = 3;
  static const int X_PLUS  = 6;

  static const int POLLS_PER_SECOND = 13000;
  static const int MOVES_PER_SECOND = 60;
  static const int MOVE_POLLS       = POLLS_PER_SECOND / MOVES_PER_SECOND;

  int _xSteps;
  int _ySteps;
  int _dx;
  int _dy;
  int _pollRate;

  static int sign(int value);

  static int magnitude(int value);

  static bool isPollRateWithin(int pollRate, int squaredDistance);

  static int pollRateFor(int xSteps, int ySteps);

public:
  MouseMovement();

  void start(int dx, int dy);

  int pollRate() const;

  bool isDone() const;

  bool isDiagonal() const;

  bool movesX() const;

  bool movesY() const;

  int stepX();

  int stepY();

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
