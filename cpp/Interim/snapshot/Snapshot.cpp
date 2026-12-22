#include "Snapshot.hpp"

#include <stdexcept>
#include <string>


Snapshot::Snapshot() :
  _size(0)
{
  for (int i = 0; i < CAPACITY; i++) {
    _words[i] = 0;
  }
}

int Snapshot::size() const {
  return _size;
}

unsigned short Snapshot::word(int index) const {
  if (index < 0 || index >= _size) {
    throw std::logic_error("the snapshot has no word " + std::to_string(index));
  }
  return _words[index];
}

void Snapshot::append(unsigned short word) {
  if (_size == CAPACITY) {
    throw std::logic_error("the snapshot is full");
  }
  _words[_size] = word;
  _size++;
}

void Snapshot::replace(int index, unsigned short word) {
  _words[index] = word;
}
