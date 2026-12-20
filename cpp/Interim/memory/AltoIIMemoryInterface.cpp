#include "AltoIIMemoryInterface.hpp"

#include "words/Word16.hpp"


AltoIIMemoryInterface::AltoIIMemoryInterface(MainMemory* mainMemory) :
  _mainMemory(mainMemory),
  _mar(0),
  _task(Task::EMULATOR),
  _extended(false),
  _refresh(false),
  _referencing(false),
  _cycle(0),
  _firstWord(0),
  _otherWord(0),
  _nextIsOtherWord(false)
{
}

unsigned short AltoIIMemoryInterface::mar() const {
  return _mar;
}

bool AltoIIMemoryInterface::isReadyForMAR() const {
  return !_referencing;
}

bool AltoIIMemoryInterface::isReadyForReadMD() const {
  return !_referencing || _cycle >= FIRST_READ_MD;
}

bool AltoIIMemoryInterface::isReadyForLoadMD() const {
  return !_referencing || _cycle >= FIRST_LOAD_MD;
}

void AltoIIMemoryInterface::loadMAR(unsigned short address, Task task, bool extended, bool refresh) {
  _mar             = address;
  _task            = task;
  _extended        = extended;
  _refresh         = refresh;
  _referencing     = true;
  _cycle           = MAR_CYCLE;
  _nextIsOtherWord = false;
}

void AltoIIMemoryInterface::cycle() {
  if (!_referencing) {
    return;
  }
  _cycle++;
  if (_cycle == FIRST_WORD_FETCHED) {
    _mainMemory->reference(_mar, _task, _extended, _refresh);
    _firstWord = _mainMemory->read(_mar, _task, _extended);
  } else if (_cycle == OTHER_WORD_FETCHED) {
    _otherWord = _mainMemory->read(otherAddress(), _task, _extended);
    _mainMemory->clockWAKEPART();
  } else if (_cycle == REFERENCE_ENDED) {
    _referencing = false;
  }
}

unsigned short AltoIIMemoryInterface::otherAddress() const {
  return Word16::fromInt(_mar ^ OTHER_WORD);
}

bool AltoIIMemoryInterface::takeOtherWord() {
  const bool other = _nextIsOtherWord;
  _nextIsOtherWord = !_nextIsOtherWord;
  return other;
}

unsigned short AltoIIMemoryInterface::readMD() {
  return takeOtherWord() ? _otherWord : _firstWord;
}

void AltoIIMemoryInterface::loadMD(unsigned short word) {
  if (!_referencing || _cycle > LAST_LOAD_MD) {
    return;
  }
  _mainMemory->write(takeOtherWord() ? otherAddress() : _mar, word, _task, _extended);
}
