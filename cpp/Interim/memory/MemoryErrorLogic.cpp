#include "MemoryErrorLogic.hpp"

#include "memory/HammingCode.hpp"
#include "words/Word16.hpp"


MemoryErrorLogic::MemoryErrorLogic() :
  _noPARTWakeup(),
  _partWakeup(&_noPARTWakeup),
  _mear(0),
  _mesr(NO_ERROR),
  _mecr(Word16::ALL_ONES),
  _tfirst(false),
  _testMode(false)
{
}

void MemoryErrorLogic::connectPARTWakeup(PARTWakeup* wakeup) {
  _partWakeup = wakeup;
}

void MemoryErrorLogic::clockTESTMODE(Task task) {
  _testMode = _tfirst && (_mecr & TEST_MODE) == 0 && task == Task::EMULATOR;
  if (_testMode) {
    _tfirst = false;
  }
}

void MemoryErrorLogic::reference(int address, int bank, unsigned int doubleWord, unsigned short checkBits) {
  if (!clocksHLATCH() || holdsError()) {
    return;
  }
  _mear = Word16::fromInt(address);
  _mesr = errorStatus(checkBits, HammingCode::parityError(doubleWord, checkBits), HammingCode::syndrome(doubleWord, checkBits), bank);
}

unsigned short MemoryErrorLogic::storedCheckBits(unsigned int doubleWord) const {
  return _testMode ? testCheckBits() : HammingCode::checkBits(doubleWord);
}

unsigned short MemoryErrorLogic::testCheckBits() const {
  return Word16::fromInt(Word16::shiftRight(Word16::complement(_mecr), TEST_BITS_SHIFT) & CHECK_BITS);
}

bool MemoryErrorLogic::clocksHLATCH() const {
  return (_mecr & ERROR_CORRECTION) != 0;
}

bool MemoryErrorLogic::holdsError() const {
  return (_mesr & ERROR_BITS) != NO_ERROR;
}

bool MemoryErrorLogic::enablesWAKEPART() const {
  const bool pok = (_mesr & PARITY_ERROR) == NO_ERROR;
  return (_mecr & SINGLE_BIT_WAKEUP) == 0 || (pok && (_mecr & DOUBLE_BIT_WAKEUP) == 0);
}

void MemoryErrorLogic::clockWAKEPART() {
  if (holdsError() && enablesWAKEPART()) {
    _partWakeup->wakePART();
  }
}

unsigned short MemoryErrorLogic::errorStatus(unsigned short checkBits, bool parityError, int syndrome, int bank) {
  const int hammingCode = checkBits >> PARITY_BIT_SIZE;
  const int parityBit   = checkBits & PARITY_BIT;
  return Word16::fromInt(hammingCode << HAMMING_CODE_SHIFT | Word16::bitOf(parityError) << PARITY_ERROR_SHIFT | parityBit << PARITY_BIT_SHIFT | syndrome << SYNDROME_SHIFT | bank);
}

bool MemoryErrorLogic::decodes(int address) {
  return address >= MEAR && address <= MECR;
}

unsigned short MemoryErrorLogic::read(int address) const {
  if (address == MEAR) {
    return _mear;
  }
  return address == MESR ? Word16::complement(_mesr) : WRITE_ONLY;
}

void MemoryErrorLogic::write(int address, unsigned short word) {
  if (address == MESR) {
    _mesr = NO_ERROR;
  } else if (address == MECR) {
    _mecr   = word;
    _tfirst = true;
  }
}

void MemoryErrorLogic::bootstrap() {
  _mecr = Word16::ALL_ONES;
}

unsigned int MemoryErrorLogic::corrected(unsigned int doubleWord, unsigned short checkBits) const {
  return clocksHLATCH() ? HammingCode::corrected(doubleWord, checkBits) : doubleWord;
}

void MemoryErrorLogic::saveTo(SnapshotWriter* writer) const {
  writer->writeWord("MEAR", _mear);
  writer->writeWord("MESR", _mesr);
  writer->writeWord("MECR", _mecr);
  writer->writeBool("TFIRST", _tfirst);
  writer->writeBool("TESTMODE", _testMode);
}

void MemoryErrorLogic::restoreFrom(SnapshotReader* reader) {
  _mear     = reader->readWord("MEAR", _mear);
  _mesr     = reader->readWord("MESR", _mesr);
  _mecr     = reader->readWord("MECR", _mecr);
  _tfirst   = reader->readBool("TFIRST", _tfirst);
  _testMode = reader->readBool("TESTMODE", _testMode);
}
