#ifndef XMMainMemory_hpp
#define XMMainMemory_hpp

#include "memory/IOArea.hpp"
#include "memory/MainMemory.hpp"
#include "memory/MemoryBoards.hpp"
#include "memory/MemoryErrorLogic.hpp"
#include "memory/PARTWakeup.hpp"
#include "microcode/Task.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"


class XMMainMemory : public MainMemory {
private:
  static const int            FIRST_IO_ADDRESS   = 0177000;
  static const int            BANK_WORDS         = 0200000;
  static const int            TASKS              = 16;
  static const int            FIRST_BANK_ADDRESS = 0177740;
  static const unsigned short BANK_FILL          = 0177760;
  static const int            NORMAL_BANK_SHIFT  = 2;
  static const int            BANK_MASK          = 3;
  static const int            MEAR_ADDRESS       = 0177024;
  static const int            MESR_ADDRESS       = 0177025;
  static const int            MECR_ADDRESS       = 0177026;
  static const int            ODD_WORD           = 1;
  static const unsigned int   EVEN_WORD_BITS     = 0xFFFF0000u;
  static const unsigned int   ODD_WORD_BITS      = 0x0000FFFFu;

  IOArea* const    _ioArea;
  MemoryBoards     _boards;
  MemoryErrorLogic _errorLogic;
  unsigned short   _bankRegisters[TASKS];

  static bool isIOArea(int address);

  static bool isBankRegister(int address);

  int bank(Task task, bool extended) const;

  int boardAddress(int address, Task task, bool extended) const;

  unsigned int fetchedDoubleWord(int location) const;

  void store(int location, unsigned short word);

  static unsigned short wordOf(unsigned int doubleWord, int address);

  static unsigned int withWord(unsigned int doubleWord, int address, unsigned short word);

  void clearBankRegisters();

public:
  explicit XMMainMemory(IOArea* ioArea);

  unsigned short read(int address) const;

  void write(int address, unsigned short word);

  unsigned short read(int address, Task task, bool extended) const;

  void write(int address, unsigned short word, Task task, bool extended);

  void bootstrap();

  void reference(int address, Task task, bool extended, bool refresh);

  void clockWAKEPART();

  void connectPARTWakeup(PARTWakeup* wakeup);

  MemoryBoards* boards();

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
