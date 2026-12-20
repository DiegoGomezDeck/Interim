#include "MouseHand.hpp"


MouseHand::MouseHand(AIMMouse* mouse) :
  _mouse(mouse),
  _x(),
  _y()
{
}

void MouseHand::move(int dx, int dy) {
  if (dx != 0) {
    _x.add(dx, MOVE_CYCLES, SHORTEST_TURN_CYCLES, X_QUARTERS_TO_TURN);
  }
  if (dy != 0) {
    _y.add(dy, MOVE_CYCLES, SHORTEST_TURN_CYCLES, Y_QUARTERS_TO_TURN);
  }
}

bool MouseHand::isMoving() const {
  return _x.isMoving() || _y.isMoving();
}

int MouseHand::cyclesToTurn() const {
  const int x = _x.cyclesToTurn();
  const int y = _y.cyclesToTurn();
  return x < y ? x : y;
}

void MouseHand::elapse(int cycles) {
  const int dx = _x.elapse(cycles);
  const int dy = _y.elapse(cycles);
  if (dx != 0 || dy != 0) {
    _mouse->move(dx, dy);
  }
}
