#include "JumperedROSCable.hpp"

#include "words/Word16.hpp"


JumperedROSCable::JumperedROSCable() :
  _command(0)
{
}

void JumperedROSCable::command(unsigned short word) {
  _command = word;
}

unsigned short JumperedROSCable::statusWord(int word) const {
  if (word == COMMAND_WORD) {
    return _command;
  }
  if (word == COMPLEMENT_WORD) {
    return Word16::fromInt(~_command);
  }
  return 0;
}
