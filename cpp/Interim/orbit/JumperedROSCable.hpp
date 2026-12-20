#ifndef JumperedROSCable_hpp
#define JumperedROSCable_hpp

#include "orbit/ROSStatusWords.hpp"


class JumperedROSCable : public ROSStatusWords {
private:
  static const int COMMAND_WORD    = 0;
  static const int COMPLEMENT_WORD = 1;

  unsigned short _command;

public:
  JumperedROSCable();

  void command(unsigned short word);

  unsigned short statusWord(int word) const;

};


#endif
