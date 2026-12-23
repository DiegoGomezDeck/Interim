#include "MouseHand.hpp"


MouseHand::MouseHand(AIMMouse* mouse) :
  _mouse(mouse),
  _x(),
  _y(),
  _xTurnedLast(false),
  _noObserver(),
  _observer(&_noObserver)
{
}

void MouseHand::connect(InputObserver* observer) {
  _observer = observer;
}

void MouseHand::move(int dx, int dy) {
  _observer->inputArrived();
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

bool MouseHand::isAtRest() const {
  return _x.isAtRest() && _y.isAtRest();
}

int MouseHand::cyclesToTurn() const {
  const int x = _x.cyclesToTurn();
  const int y = _y.cyclesToTurn();
  return x < y ? x : y;
}

void MouseHand::turnX() {
  const int dx = _x.turnIfDue(SHORTEST_TURN_CYCLES);
  if (dx != 0) {
    _y.holdOff(AltoTiming::MRT_WAKEUP_CYCLES, dx < 0 ? SHORTEST_TURN_CYCLES : AltoTiming::MRT_WAKEUP_CYCLES);
    _xTurnedLast = true;
    _mouse->move(dx, 0);
  }
}

void MouseHand::turnY() {
  const int dy = _y.turnIfDue(SHORTEST_TURN_CYCLES);
  if (dy != 0) {
    _x.holdOff(dy > 0 ? SHORTEST_TURN_CYCLES : AltoTiming::MRT_WAKEUP_CYCLES, AltoTiming::MRT_WAKEUP_CYCLES);
    _xTurnedLast = false;
    _mouse->move(0, dy);
  }
}

void MouseHand::elapse(int cycles) {
  _x.pass(cycles);
  _y.pass(cycles);
  if (_xTurnedLast) {
    turnY();
    turnX();
  } else {
    turnX();
    turnY();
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

void MouseHand::saveTo(SnapshotWriter* writer) const {
  writer->openSection("X");
  _x.saveTo(writer);
  writer->closeSection();
  writer->openSection("Y");
  _y.saveTo(writer);
  writer->closeSection();
  writer->writeBool("xTurnedLast", _xTurnedLast);
}

void MouseHand::restoreFrom(SnapshotReader* reader) {
  reader->openSection("X");
  _x.restoreFrom(reader);
  reader->closeSection();
  reader->openSection("Y");
  _y.restoreFrom(reader);
  reader->closeSection();
  _xTurnedLast = reader->readBool("xTurnedLast", _xTurnedLast);
}
