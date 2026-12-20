#ifndef MemoryErrorLogic_hpp
#define MemoryErrorLogic_hpp


class MemoryErrorLogic {
private:
  static const unsigned short NO_ERROR           = 0;
  static const int            NO_SYNDROME        = 0;
  static const int            PARITY_BIT_SIZE    = 1;
  static const int            PARITY_BIT         = 1;
  static const int            HAMMING_CODE_SHIFT = 10;
  static const int            PARITY_ERROR_SHIFT = 9;
  static const int            PARITY_BIT_SHIFT   = 8;
  static const int            SYNDROME_SHIFT     = 2;
  static const unsigned short ALL_ONES           = 0177777;
  static const unsigned short ERROR_CORRECTION   = 0000002;

  unsigned short _mear;
  unsigned short _mesr;
  unsigned short _mecr;
  bool           _error;

  static unsigned short errorStatus(unsigned short checkBits, bool parityError, int syndrome, int bank);

public:
  MemoryErrorLogic();

  void reference(int address, int bank, unsigned int doubleWord, unsigned short checkBits);

  unsigned short readMEAR() const;

  unsigned short readMESR() const;

  void storeMESR();

  void storeMECR(unsigned short word);

  unsigned int corrected(unsigned int doubleWord, unsigned short checkBits) const;

};


#endif
