#ifndef XMMainMemory_hpp
#define XMMainMemory_hpp

#include "memory/IOArea.hpp"
#include "memory/MainMemory.hpp"
#include "memory/MemoryBoards.hpp"
#include "microcode/Task.hpp"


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
  static const unsigned short ERROR_FREE_MESR    = 0177777;

  IOArea* const  _ioArea;
  MemoryBoards   _boards;
  unsigned short _bankRegisters[TASKS];
  unsigned short _mear;

  static bool isIOArea(int address);

  static bool isBankRegister(int address);

  int bank(Task task, bool extended) const;

  int boardAddress(int address, Task task, bool extended) const;

  void store(int boardAddress, unsigned short word);

  void clearBankRegisters();

public:
  explicit XMMainMemory(IOArea* ioArea);

  unsigned short read(int address) const;

  void write(int address, unsigned short word);

  unsigned short read(int address, Task task, bool extended) const;

  void write(int address, unsigned short word, Task task, bool extended);

  void resetBankRegisters();

  void reference(int address, Task task, bool extended, bool refresh);

  MemoryBoards* boards();

};


#endif
