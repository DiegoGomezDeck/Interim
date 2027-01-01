#include "AltoIMemoryInterface.hpp"

#include "memory/MemoryMap.hpp"
#include "words/Word16.hpp"


AltoIMemoryInterface::AltoIMemoryInterface(MainMemory* mainMemory) :
  _mainMemory(mainMemory),
  _mar(0),
  _task(Task::EMULATOR),
  _extended(false),
  _referencing(false),
  _cycle(0),
  _firstWord(0),
  _oddWord(0)
{
}

unsigned short AltoIMemoryInterface::mar() const {
  return _mar;
}

void AltoIMemoryInterface::loadMAR(unsigned short address, Task task, bool extended, bool refresh) {
  _mar         = address;
  _task        = task;
  _extended    = extended;
  _referencing = true;
  _cycle       = MAR_CYCLE;
}

MemoryOperation AltoIMemoryInterface::cycle() {
  if (!_referencing) {
    return MemoryOperation::LOAD_MAR;
  }
  _cycle++;
  if (_cycle == FIRST_WORD_FETCHED) {
    _firstWord = fetchedWord(_mar);
  } else if (_cycle == ODD_WORD_FETCHED) {
    _oddWord = fetchedWord(oddAddress());
  } else if (_cycle == REFERENCE_ENDED) {
    _referencing = false;
  }
  return ready();
}

MemoryOperation AltoIMemoryInterface::ready() const {
  if (_cycle >= NEXT_REFERENCE) {
    return MemoryOperation::LOAD_MAR;
  }
  return _cycle >= FIRST_WORD_MD ? MemoryOperation::READ_MD : MemoryOperation::NONE;
}

unsigned short AltoIMemoryInterface::oddAddress() const {
  return Word16::fromInt(_mar | ODD_WORD);
}

bool AltoIMemoryInterface::isIOReference() const {
  return MemoryMap::isIOAddress(_mar);
}

unsigned short AltoIMemoryInterface::fetchedWord(int address) const {
  return isIOReference() ? NOT_FETCHED : _mainMemory->read(address, _task, _extended);
}

bool AltoIMemoryInterface::isOddMAR() const {
  return (_mar & ODD_WORD) != 0;
}

unsigned short AltoIMemoryInterface::unstrobedMD() const {
  if (isIOReference()) {
    return _mainMemory->read(_mar, _task, _extended);
  }
  return isOddMAR() ? UNSTROBED_ODD_WORD : UNSTROBED;
}

unsigned short AltoIMemoryInterface::readMD() {
  if (!_referencing) {
    return unstrobedMD();
  }
  const bool odd = _cycle == ODD_WORD_MD;
  if (isIOReference()) {
    return _mainMemory->read(odd ? oddAddress() : _mar, _task, _extended);
  }
  return odd ? _oddWord : _firstWord;
}

void AltoIMemoryInterface::loadMD(unsigned short word) {
  if (!_referencing || _cycle < FIRST_WORD_MD) {
    return;
  }
  _mainMemory->write(_cycle == ODD_WORD_MD ? oddAddress() : _mar, word, _task, _extended);
}

void AltoIMemoryInterface::saveTo(SnapshotWriter* writer) const {
  writer->writeWord("MAR", _mar);
  writer->writeInt("task", (int) _task);
  writer->writeBool("extended", _extended);
  writer->writeBool("referencing", _referencing);
  writer->writeInt("cycle", _cycle);
  writer->writeWord("firstWord", _firstWord);
  writer->writeWord("oddWord", _oddWord);
}

void AltoIMemoryInterface::restoreFrom(SnapshotReader* reader) {
  _mar         = reader->readWord("MAR", _mar);
  _task        = (Task) reader->readInt("task", (int) _task);
  _extended    = reader->readBool("extended", _extended);
  _referencing = reader->readBool("referencing", _referencing);
  _cycle       = reader->readInt("cycle", _cycle);
  _firstWord   = reader->readWord("firstWord", _firstWord);
  _oddWord     = reader->readWord("oddWord", _oddWord);
}
