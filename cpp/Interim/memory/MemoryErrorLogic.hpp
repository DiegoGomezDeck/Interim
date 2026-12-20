#ifndef MemoryErrorLogic_hpp
#define MemoryErrorLogic_hpp

#include "memory/NoPARTWakeup.hpp"
#include "memory/PARTWakeup.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"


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
  static const unsigned short SINGLE_BIT_WAKEUP  = 0000010;
  static const unsigned short DOUBLE_BIT_WAKEUP  = 0000004;
  static const unsigned short ERROR_BITS         = 0001374;
  static const unsigned short PARITY_ERROR       = 0001000;

  NoPARTWakeup   _noPARTWakeup;
  PARTWakeup*    _partWakeup;
  unsigned short _mear;
  unsigned short _mesr;
  unsigned short _mecr;

  static unsigned short errorStatus(unsigned short checkBits, bool parityError, int syndrome, int bank);

  bool clocksHLATCH() const;

  bool holdsError() const;

  bool enablesWAKEPART() const;

public:
  MemoryErrorLogic();

  void connectPARTWakeup(PARTWakeup* wakeup);

  void reference(int address, int bank, unsigned int doubleWord, unsigned short checkBits);

  void clockWAKEPART();

  unsigned short readMEAR() const;

  unsigned short readMESR() const;

  void storeMESR();

  void storeMECR(unsigned short word);

  void bootstrap();

  unsigned int corrected(unsigned int doubleWord, unsigned short checkBits) const;

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
