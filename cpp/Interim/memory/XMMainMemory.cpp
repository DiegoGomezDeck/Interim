#include "XMMainMemory.hpp"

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
  return wordOf(fetchedDoubleWord(location), location);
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

unsigned int XMMainMemory::withWord(unsigned int doubleWord, int address, unsigned short word) {
  const unsigned int stored = word;
  return (address & ODD_WORD) != 0 ? (doubleWord & EVEN_WORD_BITS) | stored : (doubleWord & ODD_WORD_BITS) | stored << Word16::BITS;
}

unsigned int XMMainMemory::fetchedDoubleWord(int location) const {
  return _errorLogic.corrected(_boards.readDoubleWord(location), _boards.readCheckBits(location));
}

void XMMainMemory::store(int location, unsigned short word) {
  const unsigned int doubleWord = withWord(fetchedDoubleWord(location), location, word);
  _boards.writeDoubleWord(location, doubleWord, _errorLogic.storedCheckBits(doubleWord));
}

void XMMainMemory::clearBankRegisters() {
  for (int task = 0; task < TASKS; task++) {
    _bankRegisters[task] = 0;
  }
}

void XMMainMemory::bootstrap() {
  clearBankRegisters();
  _errorLogic.bootstrap();
}

void XMMainMemory::reference(int address, Task task, bool extended, bool refresh) {
  _errorLogic.clockTESTMODE(task);
  if (refresh || isIOArea(address)) {
    return;
  }
  const int location = boardAddress(address, task, extended);
  _errorLogic.reference(address, bank(task, extended), _boards.readDoubleWord(location), _boards.readCheckBits(location));
}

void XMMainMemory::clockWAKEPART() {
  _errorLogic.clockWAKEPART();
}

void XMMainMemory::connectPARTWakeup(PARTWakeup* wakeup) {
  _errorLogic.connectPARTWakeup(wakeup);
}

MemoryBoards* XMMainMemory::boards() {
  return &_boards;
}

void XMMainMemory::saveTo(SnapshotWriter* writer) const {
  writer->openSection("boards");
  _boards.saveTo(writer);
  writer->closeSection();
  writer->openBlock("bankRegisters");
  for (int task = 0; task < TASKS; task++) {
    writer->appendWord(_bankRegisters[task]);
  }
  writer->closeBlock();
  writer->openSection("error logic");
  _errorLogic.saveTo(writer);
  writer->closeSection();
}

void XMMainMemory::restoreFrom(SnapshotReader* reader) {
  reader->openSection("boards");
  _boards.restoreFrom(reader);
  reader->closeSection();
  reader->openBlock("bankRegisters", TASKS);
  for (int task = 0; task < TASKS; task++) {
    _bankRegisters[task] = reader->nextWord(_bankRegisters[task]);
  }
  reader->closeBlock();
  reader->openSection("error logic");
  _errorLogic.restoreFrom(reader);
  reader->closeSection();
}
