#ifndef AltoIIMemoryInterface_hpp
#define AltoIIMemoryInterface_hpp

#include "memory/MainMemory.hpp"
#include "memory/MemoryInterface.hpp"
#include "microcode/Task.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"


class AltoIIMemoryInterface : public MemoryInterface {
private:
  static const unsigned short OTHER_WORD         = 1;
  static const int            MAR_CYCLE          = 1;
  static const int            FIRST_LOAD_MD      = 3;
  static const int            FIRST_WORD_FETCHED = 3;
  static const int            LAST_LOAD_MD       = 4;
  static const int            OTHER_WORD_FETCHED = 4;
  static const int            FIRST_READ_MD      = 5;
  static const int            REFERENCE_ENDED    = 6;
  static const unsigned short NOT_FETCHED        = 0;

  MainMemory* const _mainMemory;
  unsigned short    _mar;
  Task              _task;
  bool              _extended;
  bool              _refresh;
  int               _cycle;
  unsigned short    _firstWord;
  unsigned short    _otherWord;
  bool              _nextIsOtherWord;
  bool              _readMDThisMicroinstruction;
  MemoryOperation   _ready[REFERENCE_ENDED + 1];

  unsigned short otherAddress() const;

  unsigned short selectedAddress() const;

  unsigned short selectedWord() const;

  void toggleWordSelect();

  bool isIOReference() const;

  unsigned short fetchedWord(int address) const;

  bool isReferencing() const;

  static MemoryOperation readyIn(int cycle);

  static int restoredCycle(int cycle);

public:
  explicit AltoIIMemoryInterface(MainMemory* mainMemory);

  unsigned short mar() const;

  void loadMAR(unsigned short address, Task task, bool extended, bool refresh);

  MemoryOperation cycle();

  unsigned short readMD();

  void loadMD(unsigned short word);

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
