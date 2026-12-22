#include "RingIndex.hpp"


RingIndex::RingIndex(int capacity) :
  _capacity(capacity),
  _first(0),
  _count(0)
{
}

int RingIndex::slot(int index) const {
  return (_first + index) % _capacity;
}

bool RingIndex::isEmpty() const {
  return _count == 0;
}

bool RingIndex::isFull() const {
  return _count == _capacity;
}

int RingIndex::count() const {
  return _count;
}

int RingIndex::firstSlot() const {
  return _first;
}

int RingIndex::lastSlot() const {
  return slot(_count - 1);
}

int RingIndex::addSlot() {
  const int added = slot(_count);
  _count++;
  return added;
}

void RingIndex::removeFirst() {
  _first = slot(1);
  _count--;
}

void RingIndex::removeLast() {
  _count--;
}

void RingIndex::clear() {
  _first = 0;
  _count = 0;
}
