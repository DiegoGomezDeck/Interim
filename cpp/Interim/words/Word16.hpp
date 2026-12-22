#ifndef Word16_hpp
#define Word16_hpp


class Word16 {
public:
  static const int MASK     = 0xFFFF;
  static const int SIGN_BIT = 0x8000;
  static const int MODULUS  = 0x10000;
  static const int BITS     = 16;

  static const unsigned short ALL_ONES = 0177777;

  static int bitOf(bool flag);

  static unsigned short fromInt(int value);

  static unsigned short fromUnsignedInt(unsigned int value);

  static unsigned short add(unsigned short a, unsigned short b);

  static bool carryOfAdd(unsigned short a, unsigned short b);

  static unsigned short addWithCarry(unsigned short a, unsigned short b, bool carryIn);

  static bool carryOfAddWithCarry(unsigned short a, unsigned short b, bool carryIn);

  static unsigned short complement(unsigned short word);

  static unsigned short shiftRight(unsigned short word, int count);

  static unsigned short shiftLeft(unsigned short word, int count);

  static unsigned short cycleLeft(unsigned short word, int count);

  static bool isBelow(unsigned short a, unsigned short b);

  static int toSigned(unsigned short word);

  static bool isNegative(unsigned short word);

};


#endif
