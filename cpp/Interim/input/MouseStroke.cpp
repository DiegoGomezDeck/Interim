#include "MouseStroke.hpp"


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

int MouseStroke::larger(int cycles, int otherCycles) {
  return cycles > otherCycles ? cycles : otherCycles;
}

bool MouseStroke::isMoving() const {
  return _counts != 0;
}

bool MouseStroke::isAtRest() const {
  return !isMoving() && _cyclesToMinus == 0 && _cyclesToPlus == 0;
}

int MouseStroke::cyclesToTurn() const {
  return larger(_cyclesToTurn, _counts < 0 ? _cyclesToMinus : _cyclesToPlus);
}

void MouseStroke::pass(int cycles) {
  _cyclesToMinus = larger(_cyclesToMinus - cycles, 0);
  _cyclesToPlus  = larger(_cyclesToPlus - cycles, 0);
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
  _cyclesToMinus = larger(_cyclesToMinus, minusCycles);
  _cyclesToPlus  = larger(_cyclesToPlus, plusCycles);
}

void MouseStroke::saveTo(SnapshotWriter* writer) const {
  writer->writeInt("counts", _counts);
  writer->writeInt("turnCycles", _turnCycles);
  writer->writeInt("cyclesToTurn", _cyclesToTurn);
  writer->writeInt("cyclesToMinus", _cyclesToMinus);
  writer->writeInt("cyclesToPlus", _cyclesToPlus);
}

void MouseStroke::restoreFrom(SnapshotReader* reader) {
  _counts        = reader->readInt("counts", _counts);
  _turnCycles    = reader->readInt("turnCycles", _turnCycles);
  _cyclesToTurn  = reader->readInt("cyclesToTurn", _cyclesToTurn);
  _cyclesToMinus = reader->readInt("cyclesToMinus", _cyclesToMinus);
  _cyclesToPlus  = reader->readInt("cyclesToPlus", _cyclesToPlus);
}
