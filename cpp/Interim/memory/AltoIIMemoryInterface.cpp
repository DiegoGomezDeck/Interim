#include "AltoIIMemoryInterface.hpp"

#include "memory/MemoryMap.hpp"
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
  _nextIsOtherWord(false),
  _readMDThisMicroinstruction(false)
{
}

unsigned short AltoIIMemoryInterface::mar() const {
  return _mar;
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

MemoryOperation AltoIIMemoryInterface::cycle() {
  _readMDThisMicroinstruction = false;
  if (!_referencing) {
    return MemoryOperation::LOAD_MAR;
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
  return ready();
}

MemoryOperation AltoIIMemoryInterface::ready() const {
  if (_cycle >= REFERENCE_ENDED) {
    return MemoryOperation::LOAD_MAR;
  }
  if (_cycle >= FIRST_READ_MD) {
    return MemoryOperation::READ_MD;
  }
  return _cycle >= FIRST_LOAD_MD ? MemoryOperation::LOAD_MD : MemoryOperation::NONE;
}

unsigned short AltoIIMemoryInterface::otherAddress() const {
  return Word16::fromInt(_mar ^ OTHER_WORD);
}

bool AltoIIMemoryInterface::isIOReference() const {
  return MemoryMap::isIOAddress(_mar);
}

unsigned short AltoIIMemoryInterface::selectedAddress() const {
  return _nextIsOtherWord ? otherAddress() : _mar;
}

unsigned short AltoIIMemoryInterface::selectedWord() const {
  if (isIOReference()) {
    return _mainMemory->read(selectedAddress(), _task, _extended);
  }
  return _nextIsOtherWord ? _otherWord : _firstWord;
}

void AltoIIMemoryInterface::toggleWordSelect() {
  _nextIsOtherWord = !_nextIsOtherWord;
}

unsigned short AltoIIMemoryInterface::readMD() {
  const unsigned short word = selectedWord();
  _readMDThisMicroinstruction = true;
  toggleWordSelect();
  return word;
}

void AltoIIMemoryInterface::loadMD(unsigned short word) {
  if (_readMDThisMicroinstruction) {
    toggleWordSelect();
  }
  if (!_referencing || _cycle > LAST_LOAD_MD) {
    return;
  }
  _mainMemory->write(selectedAddress(), word, _task, _extended);
  toggleWordSelect();
}

void AltoIIMemoryInterface::saveTo(SnapshotWriter* writer) const {
  writer->writeWord("MAR", _mar);
  writer->writeInt("task", (int) _task);
  writer->writeBool("extended", _extended);
  writer->writeBool("refresh", _refresh);
  writer->writeBool("referencing", _referencing);
  writer->writeInt("cycle", _cycle);
  writer->writeWord("firstWord", _firstWord);
  writer->writeWord("otherWord", _otherWord);
  writer->writeBool("nextIsOtherWord", _nextIsOtherWord);
}

void AltoIIMemoryInterface::restoreFrom(SnapshotReader* reader) {
  _mar             = reader->readWord("MAR", _mar);
  _task            = (Task) reader->readInt("task", (int) _task);
  _extended        = reader->readBool("extended", _extended);
  _refresh         = reader->readBool("refresh", _refresh);
  _referencing     = reader->readBool("referencing", _referencing);
  _cycle           = reader->readInt("cycle", _cycle);
  _firstWord       = reader->readWord("firstWord", _firstWord);
  _otherWord       = reader->readWord("otherWord", _otherWord);
  _nextIsOtherWord = reader->readBool("nextIsOtherWord", _nextIsOtherWord);
}
