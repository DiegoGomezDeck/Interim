#include "MemoryErrorLogic.hpp"

#include "memory/HammingCode.hpp"
#include "words/Word16.hpp"


MemoryErrorLogic::MemoryErrorLogic() :
  _noPARTWakeup(),
  _partWakeup(&_noPARTWakeup),
  _mear(0),
  _mesr(NO_ERROR),
  _mecr(ALL_ONES),
  _wakesPART(false)
{
}

void MemoryErrorLogic::connectPARTWakeup(PARTWakeup* wakeup) {
  _partWakeup = wakeup;
}

void MemoryErrorLogic::reference(int address, int bank, unsigned int doubleWord, unsigned short checkBits) {
  if (!clocksHLATCH()) {
    return;
  }
  const int  syndrome    = HammingCode::syndrome(doubleWord, checkBits);
  const bool parityError = HammingCode::parityError(doubleWord, checkBits);
  const bool failed      = syndrome != NO_SYNDROME || parityError;
  _wakesPART             = failed && wakesPARTOn(parityError);
  if (holdsError()) {
    return;
  }
  _mear = Word16::fromInt(address);
  _mesr = errorStatus(checkBits, parityError, syndrome, bank);
}

bool MemoryErrorLogic::clocksHLATCH() const {
  return (_mecr & ERROR_CORRECTION) != 0;
}

bool MemoryErrorLogic::holdsError() const {
  return (_mesr & ERROR_BITS) != NO_ERROR;
}

bool MemoryErrorLogic::wakesPARTOn(bool parityError) const {
  return (_mecr & SINGLE_BIT_WAKEUP) == 0 || (!parityError && (_mecr & DOUBLE_BIT_WAKEUP) == 0);
}

void MemoryErrorLogic::clockWAKEPART() {
  if (_wakesPART) {
    _partWakeup->wakePART();
  }
  _wakesPART = false;
}

unsigned short MemoryErrorLogic::errorStatus(unsigned short checkBits, bool parityError, int syndrome, int bank) {
  const int hammingCode = checkBits >> PARITY_BIT_SIZE;
  const int parityBit   = checkBits & PARITY_BIT;
  return Word16::fromInt(hammingCode << HAMMING_CODE_SHIFT | Word16::bitOf(parityError) << PARITY_ERROR_SHIFT | parityBit << PARITY_BIT_SHIFT | syndrome << SYNDROME_SHIFT | bank);
}

unsigned short MemoryErrorLogic::readMEAR() const {
  return _mear;
}

unsigned short MemoryErrorLogic::readMESR() const {
  return Word16::complement(_mesr);
}

void MemoryErrorLogic::storeMESR() {
  _mesr = NO_ERROR;
}

void MemoryErrorLogic::storeMECR(unsigned short word) {
  _mecr = word;
}

void MemoryErrorLogic::bootstrap() {
  _mecr = ALL_ONES;
}

unsigned int MemoryErrorLogic::corrected(unsigned int doubleWord, unsigned short checkBits) const {
  return clocksHLATCH() ? HammingCode::corrected(doubleWord, checkBits) : doubleWord;
}

void MemoryErrorLogic::saveTo(SnapshotWriter* writer) const {
  writer->writeWord(_mear);
  writer->writeWord(_mesr);
  writer->writeWord(_mecr);
  writer->writeBool(_wakesPART);
}

void MemoryErrorLogic::restoreFrom(SnapshotReader* reader) {
  _mear      = reader->readWord();
  _mesr      = reader->readWord();
  _mecr      = reader->readWord();
  _wakesPART = reader->readBool();
}
