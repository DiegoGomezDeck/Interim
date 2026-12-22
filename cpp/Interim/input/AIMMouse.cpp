#include "AIMMouse.hpp"

#include "input/MousePROM.hpp"


AIMMouse::AIMMouse() :
  _xPhase(0),
  _yPhase(0),
  _previousLines(0)
{
}

int AIMMouse::turned(int phase, int counts) {
  return ((phase - counts) % MousePROM::PHASES + MousePROM::PHASES) % MousePROM::PHASES;
}

int AIMMouse::lines() const {
  return MousePROM::linesOf(_yPhase, MousePROM::Y_A_LINES) | MousePROM::linesOf(_xPhase, MousePROM::X_A_LINES);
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
