#include "SnapshotReader.hpp"

#include "words/Conversions.hpp"
#include "words/Word16.hpp"

#include <stdexcept>


SnapshotReader::SnapshotReader(const Snapshot* snapshot) :
  _snapshot(snapshot),
  _next(0)
{
}

bool SnapshotReader::isAtEnd() const {
  return _next == _snapshot->size();
}

unsigned short SnapshotReader::readWord() {
  if (isAtEnd()) {
    throw std::logic_error("the snapshot has no more words");
  }
  const unsigned short word = _snapshot->word(_next);
  _next++;
  return word;
}

bool SnapshotReader::readBool() {
  return readWord() != 0;
}

int SnapshotReader::readInt() {
  const int high = Word16::toSigned(readWord());
  const int low  = readWord();
  return high * Word16::MODULUS + low;
}

long long SnapshotReader::readLong() {
  long long value = Word16::toSigned(readWord());
  for (int word = 1; word < LONG_WORDS; word++) {
    value = value * Word16::MODULUS + readWord();
  }
  return value;
}

std::string SnapshotReader::readText() {
  const int   length = readInt();
  std::string text;
  for (int index = 0; index < length; index++) {
    text.push_back(Conversions::characterOf(readWord()));
  }
  return text;
}

void SnapshotReader::readFIFO(WordFIFO* fifo) {
  const int count = readInt();
  WordFIFO  cells;
  for (int index = 0; index < WordFIFO::CAPACITY; index++) {
    cells.load(readWord());
  }
  fifo->clear();
  for (int cell = 0; cell < WordFIFO::CAPACITY; cell++) {
    fifo->load(cells.word((cell + count) % WordFIFO::CAPACITY));
  }
  for (int taken = count; taken < WordFIFO::CAPACITY; taken++) {
    fifo->take();
  }
}
