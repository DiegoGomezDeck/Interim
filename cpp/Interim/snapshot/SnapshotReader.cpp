#include "SnapshotReader.hpp"

#include "words/Conversions.hpp"
#include "words/Word16.hpp"

#include <stdexcept>


SnapshotReader::SnapshotReader(const Snapshot* snapshot) :
  _snapshot(snapshot),
  _depth(0)
{
  _entries[0] = NONE;
  _starts[0]  = 0;
  _nexts[0]   = 0;
  _ends[0]    = snapshot->size();
}

bool SnapshotReader::isAtEnd() const {
  return _nexts[_depth] == _ends[_depth];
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
  const int content = contentOf(entry);
  const int length  = lengthOf(entry);
  if (length < 0 || length > _ends[_depth] - content) {
    throw std::logic_error("the snapshot is damaged at word " + std::to_string(entry));
  }
  return content + length;
}

int SnapshotReader::entryNamed(const std::string& name) const {
  const int next  = _nexts[_depth];
  const int ahead = entryNamed(name, next, _ends[_depth]);
  return ahead == NONE ? entryNamed(name, _starts[_depth], next) : ahead;
}

int SnapshotReader::entryNamed(const std::string& name, int first, int end) const {
  for (int entry = first; entry < end; entry = endOf(entry)) {
    if (isNamed(entry, name)) {
      return entry;
    }
  }
  return NONE;
}

std::string SnapshotReader::nameOf(int entry) const {
  std::string name;
  for (int index = 0; index < _snapshot->word(entry); index++) {
    name.push_back(Conversions::characterOf(_snapshot->word(entry + 1 + index)));
  }
  return name;
}

std::string SnapshotReader::path() const {
  std::string path = nameOf(_entries[1]);
  for (int depth = 2; depth <= _depth; depth++) {
    path = path + "/" + nameOf(_entries[depth]);
  }
  return path;
}

void SnapshotReader::open(const std::string& name) {
  const int entry   = entryNamed(name);
  const int content = entry == NONE ? _nexts[_depth] : contentOf(entry);
  const int end     = entry == NONE ? _nexts[_depth] : endOf(entry);
  _nexts[_depth]    = end;
  _depth++;
  _entries[_depth] = entry;
  _starts[_depth]  = content;
  _nexts[_depth]   = content;
  _ends[_depth]    = end;
}

void SnapshotReader::openWords(const std::string& name, int words) {
  open(name);
  const int saved = _ends[_depth] - _starts[_depth];
  if (_entries[_depth] != NONE && saved != words) {
    throw std::logic_error("the snapshot has " + std::to_string(saved) + " words of " + path() + ", not " + std::to_string(words));
  }
}

void SnapshotReader::close() {
  _depth--;
}

bool SnapshotReader::has(const std::string& name) const {
  return entryNamed(name) != NONE;
}

void SnapshotReader::openSection(const std::string& name) {
  open(name);
}

void SnapshotReader::closeSection() {
  close();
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
  openWords(name, LONG_WORDS);
  const long long value = isAtEnd() ? current : readLong();
  close();
  return value;
}

unsigned short SnapshotReader::readWord() {
  if (isAtEnd()) {
    throw std::logic_error("the snapshot has no more words");
  }
  const unsigned short word = _snapshot->word(_nexts[_depth]);
  _nexts[_depth]++;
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
