#include "DoverEngine.hpp"

#include "words/Word16.hpp"


DoverEngine::DoverEngine() :
  _idle(),
  _coldStart(),
  _state(&_idle),
  _externalCommand1(0),
  _printMode(false),
  _scanLine(0)
{
}

void DoverEngine::externalCommand1(int value) {
  if ((_externalCommand1 & PRINT_REQUEST) == 0 && (value & PRINT_REQUEST) != 0) {
    _state->printRequest(this);
  }
  _externalCommand1 = value;
}

bool DoverEngine::printMode() const {
  return _printMode;
}

void DoverEngine::coldStart() {
  _printMode = true;
  _scanLine  = -BEFORE_CS5;
  _state     = &_coldStart;
}

bool DoverEngine::scanLine() {
  _scanLine++;
  return _scanLine == 0;
}

unsigned short DoverEngine::statusWord(int word) const {
  if (word == SPECIAL_0_TO_15) {
    return Word16::fromInt(LS4 | LASER_ON | READY_TEMP);
  }
  if (word == SPECIAL_16_TO_31) {
    return Word16::fromInt(AC_MONITOR | LS24_AND_LS31);
  }
  return 0;
}
