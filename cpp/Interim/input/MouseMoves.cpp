#include "MouseMoves.hpp"


MouseMoves::MouseMoves() :
  _ring(CAPACITY)
{
}

bool MouseMoves::isEmpty() const {
  return _ring.isEmpty();
}

void MouseMoves::addToLast(int dx, int dy) {
  const int last = _ring.lastSlot();
  _dxs[last]     = _dxs[last] + dx;
  _dys[last]     = _dys[last] + dy;
}

void MouseMoves::add(int dx, int dy) {
  if (_ring.isFull()) {
    addToLast(dx, dy);
    return;
  }
  const int last = _ring.addSlot();
  _dxs[last]     = dx;
  _dys[last]     = dy;
}

int MouseMoves::firstDX() const {
  return _dxs[_ring.firstSlot()];
}

int MouseMoves::firstDY() const {
  return _dys[_ring.firstSlot()];
}

void MouseMoves::removeFirst() {
  _ring.removeFirst();
}

void MouseMoves::saveTo(SnapshotWriter* writer) const {
  writer->writeInt(_ring.count());
  for (int index = 0; index < _ring.count(); index++) {
    const int slot = _ring.slot(index);
    writer->writeInt(_dxs[slot]);
    writer->writeInt(_dys[slot]);
  }
}

void MouseMoves::restoreFrom(SnapshotReader* reader) {
  _ring.clear();
  const int count = reader->readInt();
  for (int index = 0; index < count; index++) {
    const int slot = _ring.addSlot();
    _dxs[slot]     = reader->readInt();
    _dys[slot]     = reader->readInt();
  }
}
