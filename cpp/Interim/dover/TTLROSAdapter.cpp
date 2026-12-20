#include "TTLROSAdapter.hpp"

#include "words/Word16.hpp"


TTLROSAdapter::TTLROSAdapter() :
  _lastCommand(0),
  _bitClock(0),
  _motorSpeed(0)
{
}

void TTLROSAdapter::command(unsigned short word) {
  const int code     = word >> CODE_SHIFT;
  const int argument = word & ARGUMENT;
  _lastCommand = word;
  if (code == SET_BIT_CLOCK) {
    _bitClock = argument;
  } else if (code == SET_MOTOR_SPEED) {
    _motorSpeed = argument;
  }
}

unsigned short TTLROSAdapter::statusWord(int word) const {
  if (word == COMMAND_WORD) {
    return _lastCommand;
  }
  if (word == BIT_CLOCK_WORD) {
    return Word16::fromInt(_bitClock);
  }
  if (word == MOTOR_SPEED_WORD) {
    return Word16::fromInt(_motorSpeed);
  }
  return 0;
}
