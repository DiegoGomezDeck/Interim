#ifndef HammingCodeTable_hpp
#define HammingCodeTable_hpp


class HammingCodeTable {
private:
  static const int          BYTES           = 4;
  static const int          BYTE_BITS       = 8;
  static const int          BYTE_VALUES     = 256;
  static const unsigned int BYTE_MASK       = 0377u;
  static const int          PARITY_BIT_SIZE = 1;

  unsigned short _checkBitsOfZero;
  unsigned short _checkBitsFlipped[BYTES * BYTE_VALUES];

  void fill(int position);

  int checkBitsFlippedBy(unsigned int doubleWord, int position) const;

public:
  HammingCodeTable();

  unsigned short checkBits(unsigned int doubleWord) const;

  int syndrome(unsigned int doubleWord, unsigned short storedCheckBits) const;

  bool parityError(unsigned int doubleWord, unsigned short storedCheckBits) const;

  unsigned int corrected(unsigned int doubleWord, unsigned short storedCheckBits) const;

};


#endif
