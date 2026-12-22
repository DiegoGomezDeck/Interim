#include "AIMMouse.hpp"

#include "input/MousePROM.hpp"


AIMMouse::AIMMouse() :
  _xPhase(0),
  _yPhase(0),
  _previousLines(0)
{
}

int AIMMouse::turned(int phase, int counts) {
  return ((phase - counts) % PHASES + PHASES) % PHASES;
}

int AIMMouse::linesOf(int phase, int firstA) {
  const int line1 = phase == 1 || phase == 2 ? 1 : 0;
  const int line2 = phase >= 2 ? 1 : 0;
  return (line1 << firstA) | (line2 << (firstA + 2));
}

int AIMMouse::lines() const {
  return linesOf(_yPhase, Y_A_LINES) | linesOf(_xPhase, X_A_LINES);
}

void AIMMouse::move(int dx, int dy) {
  _xPhase = turned(_xPhase, dx);
  _yPhase = turned(_yPhase, dy);
}

int AIMMouse::readMouse() {
  const int current = lines();
  const int code    = MousePROM::read(current | (_previousLines << 1));
  _previousLines    = current;
  return code;
}

void AIMMouse::saveTo(SnapshotWriter* writer) const {
  writer->writeInt("xPhase", _xPhase);
  writer->writeInt("yPhase", _yPhase);
  writer->writeInt("previousLines", _previousLines);
}

void AIMMouse::restoreFrom(SnapshotReader* reader) {
  _xPhase        = reader->readInt("xPhase", _xPhase);
  _yPhase        = reader->readInt("yPhase", _yPhase);
  _previousLines = reader->readInt("previousLines", _previousLines);
}
