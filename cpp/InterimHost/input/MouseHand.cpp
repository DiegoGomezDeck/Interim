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
  _x.pass(cycles);
  _y.pass(cycles);
  const int dx = _x.turnIfDue(SHORTEST_TURN_CYCLES);
  if (dx != 0) {
    _y.holdOff(MRT_WAKEUP_CYCLES);
  }
  const int dy = _y.turnIfDue(SHORTEST_TURN_CYCLES);
  if (dy != 0) {
    _x.holdOff(MRT_WAKEUP_CYCLES);
  }
  if (dx != 0 || dy != 0) {
    _mouse->move(dx, dy);
  }
}

void MouseHand::run(AltoHardware* machine, int cycles) {
  int left = cycles;
  while (left > 0) {
    const int turn  = cyclesToTurn();
    const int slice = turn < left ? turn : left;
    machine->run(slice);
    elapse(slice);
    left = left - slice;
  }
}
