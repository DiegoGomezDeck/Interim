#ifndef NovaInstruction_hpp
#define NovaInstruction_hpp

#include "words/Word16Field.hpp"


class NovaInstruction {
private:
  static const int         BUS_0_TO_7    = 0177400;
  static const int         CY_Z          = 1;
  static const int         CY_O          = 2;
  static const int         CY_C          = 3;
  static const int         SKP           = 1;
  static const int         SZC           = 2;
  static const int         SNC           = 3;
  static const int         SZR           = 4;
  static const int         SNR           = 5;
  static const int         SEZ           = 6;
  static const int         SBN           = 7;
  static const int         SH_COMPLEMENT = 3;
  static const Word16Field IR_0;
  static const Word16Field IR_1_TO_2;
  static const Word16Field IR_1_TO_7;
  static const Word16Field IR_3_TO_4;
  static const Word16Field IR_6_TO_7;
  static const Word16Field IR_8;
  static const Word16Field IR_8_TO_9;
  static const Word16Field IR_8_TO_15;
  static const Word16Field IR_10_TO_11;
  static const Word16Field IR_12;
  static const Word16Field IR_13_TO_15;

public:
  static bool isArithmetic(unsigned short ir);

  static int acs(unsigned short ir);

  static int acd(unsigned short ir);

  static bool isNoLoad(unsigned short ir);

  static int shComplement(unsigned short ir);

  static int dispatchAddress(unsigned short ir);

  static unsigned short disp(unsigned short ir);

  static bool skips(unsigned short ir, unsigned short result, bool carry);

  static bool carryOfCY(unsigned short ir, bool carry);

  static bool carryOfFunction(bool carry, bool aluc0);

};


#endif
