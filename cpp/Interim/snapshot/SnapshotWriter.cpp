#include "SnapshotWriter.hpp"

#include "words/Conversions.hpp"
#include "words/Word16.hpp"


SnapshotWriter::SnapshotWriter(Snapshot* snapshot) :
  _snapshot(snapshot)
{
}

void SnapshotWriter::writeWord(unsigned short word) {
  _snapshot->append(word);
}

void SnapshotWriter::writeBool(bool flag) {
  writeWord(Word16::fromInt(Word16::bitOf(flag)));
}

void SnapshotWriter::writeInt(int value) {
  writeWord(Conversions::toUnsignedShort(value >> Word16::BITS));
  writeWord(Conversions::toUnsignedShort(value));
}

void SnapshotWriter::writeLong(long long value) {
  for (int word = LONG_WORDS - 1; word >= 0; word--) {
    writeWord(Conversions::lowWordOf(value >> (word * Word16::BITS)));
  }
}

void SnapshotWriter::writeText(const std::string& text) {
  const int length = Conversions::lengthOf(text);
  writeInt(length);
  for (int index = 0; index < length; index++) {
    writeWord(Word16::fromInt(Conversions::codeAt(text, index)));
  }
}

void SnapshotWriter::writeFIFO(const WordFIFO& fifo) {
  writeInt(fifo.count());
  for (int index = 0; index < WordFIFO::CAPACITY; index++) {
    writeWord(fifo.word(index));
  }
}
