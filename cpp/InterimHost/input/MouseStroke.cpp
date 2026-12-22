#include "MouseStroke.hpp"

#include <algorithm>


static const int QUARTERS = 4;

MouseStroke::MouseStroke() :
  _counts(0),
  _turnCycles(0),
  _cyclesToTurn(STILL),
  _cyclesToMinus(0),
  _cyclesToPlus(0)
{
}

void MouseStroke::add(int counts, int moveCycles, int shortestTurnCycles, int quartersToFirstTurn) {
  _counts = _counts + counts;
  if (_counts == 0) {
    _cyclesToTurn = STILL;
    return;
  }
  const int distance = _counts < 0 ? -_counts : _counts;
  const int spread   = moveCycles / distance;
  _turnCycles        = spread > shortestTurnCycles ? spread : shortestTurnCycles;
  _cyclesToTurn      = _turnCycles * quartersToFirstTurn / QUARTERS;
}

bool MouseStroke::isMoving() const {
  return _counts != 0;
}

int MouseStroke::cyclesToTurn() const {
  return std::max(_cyclesToTurn, _counts < 0 ? _cyclesToMinus : _cyclesToPlus);
}

void MouseStroke::pass(int cycles) {
  _cyclesToMinus = std::max(_cyclesToMinus - cycles, 0);
  _cyclesToPlus  = std::max(_cyclesToPlus - cycles, 0);
  if (_counts != 0) {
    _cyclesToTurn = _cyclesToTurn - cycles;
  }
}

int MouseStroke::turnIfDue(int shortestTurnCycles) {
  if (_counts == 0 || cyclesToTurn() > 0) {
    return 0;
  }
  const int count = _counts < 0 ? -1 : 1;
  _counts         = _counts - count;
  _cyclesToTurn   = _counts == 0 ? STILL : _cyclesToTurn + _turnCycles;
  holdOff(shortestTurnCycles, shortestTurnCycles);
  return count;
}

void MouseStroke::holdOff(int minusCycles, int plusCycles) {
  _cyclesToMinus = std::max(_cyclesToMinus, minusCycles);
  _cyclesToPlus  = std::max(_cyclesToPlus, plusCycles);
}
