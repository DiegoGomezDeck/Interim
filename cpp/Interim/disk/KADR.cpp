#include "KADR.hpp"

#include "words/Word16.hpp"


const Word16Field KADR::C_8_TO_9 = Word16Field(6, 2);
const Word16Field KADR::C_14     = Word16Field(1, 1);

KADR::KADR() :
  _word(0),
  _record(0),
  _dataTransfer(false)
{
}

void KADR::load(unsigned short bus) {
  _word         = Word16::fromInt(bus & BUS_8_TO_13);
  _record       = 0;
  _dataTransfer = !C_14.isSetIn(bus);
}

bool KADR::xfrdat() const {
  return _dataTransfer;
}

int KADR::rwc() const {
  const int action = C_8_TO_9.extractFrom(_word);
  if (action == READ_ACTION) {
    return RWC_READ;
  }
  return action == CHECK_ACTION ? RWC_CHECK : RWC_WRITE;
}

bool KADR::isWrite() const {
  return rwc() == RWC_WRITE;
}

int KADR::recno() const {
  return ((_word & RECNO_0) != 0 ? NEXT_08 : 0) | ((_word & RECNO_1) != 0 ? NEXT_09 : 0);
}

void KADR::increcno() {
  const unsigned short recno1 = (_word & RECNO_0) != 0 ? RECNO_1 : 0;
  const unsigned short recno0 = (_word & RECNO_1) != 0 ? 0 : RECNO_0;
  _word = Word16::fromInt((Word16::shiftLeft(_word, RECORD_SHIFT) & A36_A37) | recno1 | recno0);
  _record++;
}

bool KADR::hasRecord() const {
  return _record <= (int) DiskRecord::DATA;
}

DiskRecord KADR::record() const {
  return (DiskRecord) _record;
}

void KADR::saveTo(SnapshotWriter* writer) const {
  writer->writeWord("KADR", _word);
  writer->writeInt("record", _record);
  writer->writeBool("dataTransfer", _dataTransfer);
}

void KADR::restoreFrom(SnapshotReader* reader) {
  _word         = reader->readWord("KADR", _word);
  _record       = reader->readInt("record", _record);
  _dataTransfer = reader->readBool("dataTransfer", _dataTransfer);
}
