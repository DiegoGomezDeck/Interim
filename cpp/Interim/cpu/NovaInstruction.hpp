#ifndef NovaInstruction_hpp
#define NovaInstruction_hpp

#include "words/Word16Field.hpp"


class NovaInstruction {
private:
  static const int         BUS_0_TO_7 = 0177400;
  static const Word16Field IR_6_TO_7;
  static const Word16Field IR_8;
  static const Word16Field IR_8_TO_15;

public:
  static unsigned short disp(unsigned short ir);

};


#endif
