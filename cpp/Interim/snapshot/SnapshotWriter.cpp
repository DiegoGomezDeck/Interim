#include "SnapshotWriter.hpp"

#include "words/Conversions.hpp"
#include "words/Word16.hpp"


SnapshotWriter::SnapshotWriter(Snapshot* snapshot) :
  _snapshot(snapshot),
  _depth(0)
{
}

void SnapshotWriter::appendText(const std::string& text) {
  for (int index = 0; index < Conversions::lengthOf(text); index++) {
    appendWord(Word16::fromInt(Conversions::codeAt(text, index)));
  }
}

void SnapshotWriter::open(const std::string& name) {
  appendWord(Word16::fromInt(Conversions::lengthOf(name)));
  appendText(name);
  writeInt(0);
  _contents[_depth] = _snapshot->size();
  _depth++;
}

void SnapshotWriter::close() {
  _depth--;
  const int content = _contents[_depth];
  const int length  = _snapshot->size() - content;
  _snapshot->replace(content - LENGTH_WORDS, Word16::fromInt(length >> Word16::BITS));
  _snapshot->replace(content - 1, Word16::fromInt(length));
}

void SnapshotWriter::openSection(const std::string& name) {
  open(name);
}

void SnapshotWriter::closeSection() {
  close();
}

void SnapshotWriter::openBlock(const std::string& name) {
  open(name);
}

void SnapshotWriter::appendWord(unsigned short word) {
  _snapshot->append(word);
}

void SnapshotWriter::appendBool(bool flag) {
  appendWord(Word16::fromInt(Word16::bitOf(flag)));
}

void SnapshotWriter::closeBlock() {
  close();
}

void SnapshotWriter::writeWord(const std::string& name, unsigned short word) {
  writeInt(name, word);
}

void SnapshotWriter::writeBool(const std::string& name, bool flag) {
  writeLong(name, Word16::bitOf(flag));
}

void SnapshotWriter::writeInt(const std::string& name, int value) {
  writeLong(name, value);
}

void SnapshotWriter::writeLong(const std::string& name, long long value) {
  open(name);
  writeLong(value);
  close();
}

void SnapshotWriter::writeText(const std::string& name, const std::string& text) {
  openBlock(name);
  appendText(text);
  closeBlock();
}

void SnapshotWriter::writeFIFO(const std::string& name, const WordFIFO& fifo) {
  openBlock(name);
  appendWord(Word16::fromInt(fifo.count()));
  for (int index = 0; index < WordFIFO::CAPACITY; index++) {
    appendWord(fifo.word(index));
  }
  closeBlock();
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
