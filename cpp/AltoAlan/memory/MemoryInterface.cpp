#include "MemoryInterface.hpp"

#include "words/Word16.hpp"


MemoryInterface::MemoryInterface(MainMemory* mainMemory) :
  _mainMemory(mainMemory),
  _mar(0),
  _task(Task::EMULATOR),
  _extended(false),
  _referencing(false),
  _cycle(0),
  _firstWord(0),
  _otherWord(0),
  _nextIsOtherWord(false)
{
}

unsigned short MemoryInterface::mar() const {
  return _mar;
}

bool MemoryInterface::isReadyForMAR() const {
  return !_referencing;
}

bool MemoryInterface::isReadyForReadMD() const {
  return !_referencing || _cycle >= FIRST_READ_MD;
}

bool MemoryInterface::isReadyForLoadMD() const {
  return !_referencing || _cycle >= FIRST_LOAD_MD;
}

void MemoryInterface::loadMAR(unsigned short address, Task task, bool extended) {
  _mar             = address;
  _task            = task;
  _extended        = extended;
  _referencing     = true;
  _cycle           = MAR_CYCLE;
  _nextIsOtherWord = false;
}

void MemoryInterface::cycle() {
  if (!_referencing) {
    return;
  }
  _cycle++;
  if (_cycle == FIRST_WORD_FETCHED) {
    _firstWord = _mainMemory->read(_mar, _task, _extended);
  } else if (_cycle == OTHER_WORD_FETCHED) {
    _otherWord = _mainMemory->read(otherAddress(), _task, _extended);
  } else if (_cycle == REFERENCE_ENDED) {
    _referencing = false;
  }
}

unsigned short MemoryInterface::otherAddress() const {
  return Word16::fromInt(_mar ^ OTHER_WORD);
}

bool MemoryInterface::takeOtherWord() {
  const bool other = _nextIsOtherWord;
  _nextIsOtherWord = !_nextIsOtherWord;
  return other;
}

unsigned short MemoryInterface::readMD() {
  return takeOtherWord() ? _otherWord : _firstWord;
}

void MemoryInterface::loadMD(unsigned short word) {
  if (!_referencing || _cycle > LAST_LOAD_MD) {
    return;
  }
  _mainMemory->write(takeOtherWord() ? otherAddress() : _mar, word, _task, _extended);
}
