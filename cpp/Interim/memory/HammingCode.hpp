#ifndef HammingCode_hpp
#define HammingCode_hpp


class HammingCode {
private:
  static const unsigned int A75             = 0x48911122u;
  static const unsigned int A76             = 0x92244448u;
  static const unsigned int A86             = 0x24488891u;
  static const unsigned int A64             = 0x71E30000u;
  static const unsigned int A85             = 0x0000C3C7u;
  static const unsigned int A66             = 0x0FE00000u;
  static const unsigned int A84             = 0x00003FC0u;
  static const unsigned int A63             = 0x001FC000u;
  static const unsigned int A87             = 0x0000003Fu;
  static const unsigned int A65             = 0xED380000u;
  static const unsigned int A74             = 0x000265B4u;
  static const int          PARITY_BIT_SIZE = 1;
  static const int          DATA_BITS       = 32;
  static const int          LAST_DATA_BIT   = 31;

  static int odd(unsigned int doubleWord, unsigned int chip);

  static int even(unsigned int doubleWord, unsigned int chip);

  static int oddParity(unsigned int value);

  static int hammingCode(unsigned int doubleWord);

  static int parityBit(unsigned int doubleWord);

public:
  static const int NO_BAD_BIT = -1;

  static unsigned short checkBits(unsigned int doubleWord);

  static int syndrome(unsigned int doubleWord, unsigned short checkBits);

  static bool parityError(unsigned int doubleWord, unsigned short checkBits);

  static int badBit(int syndrome);

  static unsigned int corrected(unsigned int doubleWord, unsigned short checkBits);

};


#endif
