#include "JumperedROSCable.hpp"

#include "words/Word16.hpp"


JumperedROSCable::JumperedROSCable() :
  _command(0)
{
}

void JumperedROSCable::command(unsigned short word) {
  _command = word;
}

int JumperedROSCable::statusNibble(int address) const {
  const int shift = (LAST_NIBBLE - address % NIBBLES_PER_WORD) * NIBBLE_BITS;
  return (statusWord(address / NIBBLES_PER_WORD) >> shift) & NIBBLE;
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
