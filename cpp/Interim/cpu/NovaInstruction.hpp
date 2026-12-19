#ifndef NovaInstruction_hpp
#define NovaInstruction_hpp

#include "words/Word16Field.hpp"


class NovaInstruction {
private:
  static const int         BUS_0_TO_7 = 0177400;
  static const int         COM        = 0;
  static const int         MOV        = 2;
  static const int         AND        = 7;
  static const int         CY_Z       = 1;
  static const int         CY_O       = 2;
  static const int         CY_C       = 3;
  static const int         SKP        = 1;
  static const int         SZC        = 2;
  static const int         SNC        = 3;
  static const int         SZR        = 4;
  static const int         SNR        = 5;
  static const int         SEZ        = 6;
  static const int         SBN        = 7;
  static const Word16Field IR_5_TO_7;
  static const Word16Field IR_6_TO_7;
  static const Word16Field IR_8;
  static const Word16Field IR_8_TO_15;
  static const Word16Field IR_10_TO_11;
  static const Word16Field IR_13_TO_15;

public:
  static unsigned short disp(unsigned short ir);

  static bool skips(unsigned short ir, unsigned short result, bool carry);

  static bool carryOfCY(unsigned short ir, bool carry);

  static bool carryOfFunction(unsigned short ir, bool carry, bool aluc0);

};


#endif
