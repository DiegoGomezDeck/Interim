#ifndef JumperedROSCable_hpp
#define JumperedROSCable_hpp

#include "orbit/ROSInterface.hpp"


class JumperedROSCable : public ROSInterface {
private:
  static const int NIBBLES_PER_WORD = 4;
  static const int NIBBLE_BITS      = 4;
  static const int LAST_NIBBLE      = 3;
  static const int NIBBLE           = 017;
  static const int COMMAND_WORD     = 0;
  static const int COMPLEMENT_WORD  = 1;

  unsigned short _command;

  unsigned short statusWord(int word) const;

public:
  JumperedROSCable();

  void command(unsigned short word);

  int statusNibble(int address) const;

};


#endif
