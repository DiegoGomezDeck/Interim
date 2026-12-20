#include "XMMainMemory.hpp"

#include "memory/HammingCode.hpp"
#include "words/Word16.hpp"


XMMainMemory::XMMainMemory(IOArea* ioArea) :
  _ioArea(ioArea),
  _boards(),
  _errorLogic()
{
  clearBankRegisters();
}

bool XMMainMemory::isIOArea(int address) {
  return address >= FIRST_IO_ADDRESS;
}

bool XMMainMemory::isBankRegister(int address) {
  return address >= FIRST_BANK_ADDRESS && address < FIRST_BANK_ADDRESS + TASKS;
}

int XMMainMemory::bank(Task task, bool extended) const {
  const int bankRegister = _bankRegisters[(int) task];
  return extended ? bankRegister & BANK_MASK : (bankRegister >> NORMAL_BANK_SHIFT) & BANK_MASK;
}

int XMMainMemory::boardAddress(int address, Task task, bool extended) const {
  return bank(task, extended) * BANK_WORDS + address;
}

unsigned short XMMainMemory::read(int address) const {
  return read(address, Task::EMULATOR, false);
}

void XMMainMemory::write(int address, unsigned short word) {
  write(address, word, Task::EMULATOR, false);
}

unsigned short XMMainMemory::read(int address, Task task, bool extended) const {
  if (address == MEAR_ADDRESS) {
    return _errorLogic.readMEAR();
  }
  if (address == MESR_ADDRESS) {
    return _errorLogic.readMESR();
  }
  if (isBankRegister(address)) {
    return Word16::fromInt(BANK_FILL | _bankRegisters[address - FIRST_BANK_ADDRESS]);
  }
  if (isIOArea(address)) {
    return _ioArea->read(address);
  }
  const int location = boardAddress(address, task, extended);
  return wordOf(_errorLogic.corrected(_boards.readDoubleWord(location), _boards.readCheckBits(location)), address);
}

void XMMainMemory::write(int address, unsigned short word, Task task, bool extended) {
  if (address == MESR_ADDRESS) {
    _errorLogic.storeMESR();
  } else if (address == MECR_ADDRESS) {
    _errorLogic.storeMECR(word);
  } else if (isBankRegister(address)) {
    _bankRegisters[address - FIRST_BANK_ADDRESS] = word;
  } else if (isIOArea(address)) {
    _ioArea->write(address, word);
  } else {
    store(boardAddress(address, task, extended), word);
  }
}

unsigned short XMMainMemory::wordOf(unsigned int doubleWord, int address) {
  return Word16::fromUnsignedInt((address & ODD_WORD) != 0 ? doubleWord : doubleWord >> Word16::BITS);
}

void XMMainMemory::store(int boardAddress, unsigned short word) {
  _boards.write(boardAddress, word);
  _boards.writeCheckBits(boardAddress, HammingCode::checkBits(_boards.readDoubleWord(boardAddress)));
}

void XMMainMemory::clearBankRegisters() {
  for (int task = 0; task < TASKS; task++) {
    _bankRegisters[task] = 0;
  }
}

void XMMainMemory::resetBankRegisters() {
  clearBankRegisters();
}

void XMMainMemory::reference(int address, Task task, bool extended, bool refresh) {
  if (refresh || isIOArea(address)) {
    return;
  }
  const int location = boardAddress(address, task, extended);
  _errorLogic.reference(address, bank(task, extended), _boards.readDoubleWord(location), _boards.readCheckBits(location));
}

MemoryBoards* XMMainMemory::boards() {
  return &_boards;
}
