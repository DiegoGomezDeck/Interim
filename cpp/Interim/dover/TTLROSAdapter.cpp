#include "TTLROSAdapter.hpp"

#include "words/Word16.hpp"


TTLROSAdapter::TTLROSAdapter() :
  _lastCommand(0),
  _scales(0),
  _bitClock(0),
  _motorSpeed(0)
{
}

void TTLROSAdapter::command(unsigned short word) {
  const int argument = word & ARGUMENT;
  _lastCommand = word;
  switch (word >> CODE_SHIFT) {
    case SET_SCALES:
      _scales = argument;
      break;
    case SET_BIT_CLOCK:
      _bitClock = argument;
      break;
    case SET_MOTOR_SPEED:
      _motorSpeed = argument;
      break;
    default:
      break;
  }
}

unsigned short TTLROSAdapter::statusWord(int word) const {
  switch (word) {
    case COMMAND_WORD:
      return _lastCommand;
    case BIT_CLOCK_WORD:
      return Word16::fromInt(((_scales >> BIT_SCALE_SHIFT) & SCALE) << SCALE_STATUS_SHIFT | _bitClock);
    case MOTOR_SPEED_WORD:
      return Word16::fromInt(((_scales >> MOTOR_SCALE_SHIFT) & SCALE) << SCALE_STATUS_SHIFT | _motorSpeed);
    case LINE_SYNC_WORD:
      return Word16::fromInt(scaleBit(EXTEND_VIDEO, STATUS_BIT_2) | scaleBit(TEST_PAGE_SYNC, STATUS_BIT_3));
    case PAGE_SYNC_WORD:
      return Word16::fromInt(scaleBit(COMMAND_LOCAL, STATUS_BIT_1) | scaleBit(COMMAND_BEAM_ON, STATUS_BIT_2) | scaleBit(TEST_MODE, STATUS_BIT_3));
    default:
      return 0;
  }
}

int TTLROSAdapter::scaleBit(int scale, int statusBit) const {
  return (_scales & scale) != 0 ? statusBit : 0;
}
