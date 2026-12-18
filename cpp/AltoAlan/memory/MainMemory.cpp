#include "MainMemory.hpp"

#include "words/Word16.hpp"


MainMemory::MainMemory(IOArea* ioArea) :
  _ioArea(ioArea)
{
  for (int address = 0; address < BANKS * BANK_WORDS; address++) {
    _words[address] = 0;
  }
  resetBankRegisters();
}

bool MainMemory::isIOArea(int address) {
  return address >= FIRST_IO_ADDRESS;
}

bool MainMemory::isBankRegister(int address) {
  return address >= FIRST_BANK_ADDRESS && address < FIRST_BANK_ADDRESS + TASKS;
}

int MainMemory::bank(Task task, bool extended) const {
  const int bankRegister = _bankRegisters[(int) task];
  return extended ? bankRegister & BANK_MASK : (bankRegister >> NORMAL_BANK_SHIFT) & BANK_MASK;
}

unsigned short MainMemory::read(int address) const {
  return read(address, Task::EMULATOR, false);
}

void MainMemory::write(int address, unsigned short word) {
  write(address, word, Task::EMULATOR, false);
}

unsigned short MainMemory::read(int address, Task task, bool extended) const {
  if (isBankRegister(address)) {
    return Word16::fromInt(BANK_FILL | _bankRegisters[address - FIRST_BANK_ADDRESS]);
  }
  if (isIOArea(address)) {
    return _ioArea->read(address);
  }
  return _words[bank(task, extended) * BANK_WORDS + address];
}

void MainMemory::write(int address, unsigned short word, Task task, bool extended) {
  if (isBankRegister(address)) {
    _bankRegisters[address - FIRST_BANK_ADDRESS] = word;
  } else if (isIOArea(address)) {
    _ioArea->write(address, word);
  } else {
    _words[bank(task, extended) * BANK_WORDS + address] = word;
  }
}

void MainMemory::resetBankRegisters() {
  for (int task = 0; task < TASKS; task++) {
    _bankRegisters[task] = 0;
  }
}
