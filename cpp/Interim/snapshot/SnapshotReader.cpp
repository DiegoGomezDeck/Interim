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

bool SnapshotReader::isNamed(int entry, const std::string& name) const {
  const int length = Conversions::lengthOf(name);
  if (_snapshot->word(entry) != length) {
    return false;
  }
  for (int index = 0; index < length; index++) {
    if (_snapshot->word(entry + 1 + index) != Conversions::codeAt(name, index)) {
      return false;
    }
  }
  return true;
}

int SnapshotReader::contentOf(int entry) const {
  return entry + 1 + _snapshot->word(entry) + LENGTH_WORDS;
}

int SnapshotReader::lengthOf(int entry) const {
  const int content = contentOf(entry);
  return Word16::toSigned(_snapshot->word(content - LENGTH_WORDS)) * Word16::MODULUS + _snapshot->word(content - 1);
}

int SnapshotReader::endOf(int entry) const {
  return contentOf(entry) + lengthOf(entry);
}

int SnapshotReader::entryNamed(const std::string& name) const {
  const int ahead = entryNamed(name, _next, _snapshot->size());
  return ahead == NONE ? entryNamed(name, 0, _next) : ahead;
}

int SnapshotReader::entryNamed(const std::string& name, int first, int end) const {
  for (int entry = first; entry < end; entry = endOf(entry)) {
    if (isNamed(entry, name)) {
      return entry;
    }
  }
  return NONE;
}

unsigned short SnapshotReader::readWord(const std::string& name, unsigned short current) {
  return Word16::fromInt(readInt(name, current));
}

bool SnapshotReader::readBool(const std::string& name, bool current) {
  return readLong(name, Word16::bitOf(current)) != 0;
}

int SnapshotReader::readInt(const std::string& name, int current) {
  return Conversions::lowIntOf(readLong(name, current));
}

long long SnapshotReader::readLong(const std::string& name, long long current) {
  const int entry = entryNamed(name);
  if (entry == NONE) {
    return current;
  }
  _next = contentOf(entry);
  return readLong();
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
