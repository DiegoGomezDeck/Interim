#include "SnapshotReader.hpp"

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
