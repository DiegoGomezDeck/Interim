#ifndef MouseMotion_hpp
#define MouseMotion_hpp

#include "cpu/Mouse.hpp"
#include "input/MouseMovement.hpp"
#include "input/MouseMoves.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"


class MouseMotion : public Mouse {
private:
  static const int NO_MOTION = 0;

  MouseMoves    _moves;
  MouseMovement _currentMove;
  bool          _hasCurrentMove;
  bool          _yTurn;
  int           _pollCounter;

  void startNextMove();

  bool isStepDue() const;

  int alternateStep();

  int step();

  int stepCurrentMove();

public:
  MouseMotion();

  void move(int dx, int dy);

  int readMouse();

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
