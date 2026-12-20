#ifndef MouseFollower_hpp
#define MouseFollower_hpp

#include "input/MouseLocation.hpp"
#include "input/PacedInput.hpp"


class MouseFollower {
private:
  static const int SETTLED_FRAMES = 2;

  const MouseLocation* const _location;
  PacedInput* const          _input;

  bool _isFollowing;
  int  _targetX;
  int  _targetY;

  bool _hasMoved;
  int  _moveFromX;
  int  _moveFromY;
  int  _moveToX;
  int  _moveToY;

  int _lastX;
  int _lastY;
  int _stillFrames;

  void countStillFrames();

  bool isAt(int x, int y) const;

  bool isMoveTaken() const;

  bool isKeptFromTarget() const;

  void moveToTarget();

public:
  MouseFollower(const MouseLocation* location, PacedInput* input);

  void follow(int x, int y);

  void stop();

  void step();

};


#endif
