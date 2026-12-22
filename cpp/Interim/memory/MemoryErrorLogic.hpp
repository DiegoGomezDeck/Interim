#ifndef MemoryErrorLogic_hpp
#define MemoryErrorLogic_hpp

#include "memory/HammingCodeTable.hpp"
#include "memory/NoPARTWakeup.hpp"
#include "memory/PARTWakeup.hpp"
#include "microcode/Task.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"


class MemoryErrorLogic {
private:
  static const int            MEAR               = 0177024;
  static const int            MESR               = 0177025;
  static const int            MECR               = 0177026;
  static const unsigned short WRITE_ONLY         = 0;
  static const unsigned short NO_ERROR           = 0;
  static const int            PARITY_BIT_SIZE    = 1;
  static const int            PARITY_BIT         = 1;
  static const int            HAMMING_CODE_SHIFT = 10;
  static const int            PARITY_ERROR_SHIFT = 9;
  static const int            PARITY_BIT_SHIFT   = 8;
  static const int            SYNDROME_SHIFT     = 2;
  static const unsigned short ERROR_CORRECTION   = 0000002;
  static const unsigned short SINGLE_BIT_WAKEUP  = 0000010;
  static const unsigned short DOUBLE_BIT_WAKEUP  = 0000004;
  static const unsigned short ERROR_BITS         = 0001374;
  static const unsigned short PARITY_ERROR       = 0001000;
  static const unsigned short TEST_MODE          = 0000020;
  static const int            TEST_BITS_SHIFT    = 5;
  static const int            CHECK_BITS         = 0177;

  NoPARTWakeup     _noPARTWakeup;
  HammingCodeTable _hammingCode;
  PARTWakeup*      _partWakeup;
  unsigned short   _mear;
  unsigned short   _mesr;
  unsigned short   _mecr;
  bool             _tfirst;
  bool             _testMode;

  static unsigned short errorStatus(unsigned short checkBits, bool parityError, int syndrome, int bank);

  unsigned short testCheckBits() const;

  bool clocksHLATCH() const;

  bool holdsError() const;

  bool enablesWAKEPART() const;

public:
  MemoryErrorLogic();

  void connectPARTWakeup(PARTWakeup* wakeup);

  void clockTESTMODE(Task task);

  void reference(int address, int bank, unsigned int doubleWord, unsigned short checkBits);

  unsigned short storedCheckBits(unsigned int doubleWord) const;

  void clockWAKEPART();

  static bool decodes(int address);

  unsigned short read(int address) const;

  void write(int address, unsigned short word);

  void bootstrap();

  unsigned int corrected(unsigned int doubleWord, unsigned short checkBits) const;

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
