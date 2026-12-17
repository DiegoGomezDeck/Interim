#include "MouseMoves.hpp"


MouseMoves::MouseMoves() :
  _first(0),
  _count(0)
{
}

bool MouseMoves::isEmpty() const {
  return _count == 0;
}

int MouseMoves::slot(int index) const {
  return (_first + index) % CAPACITY;
}

void MouseMoves::add(int dx, int dy) {
  const int last = slot(_count);
  _dxs[last]     = dx;
  _dys[last]     = dy;
  _count++;
}

int MouseMoves::firstDX() const {
  return _dxs[_first];
}

int MouseMoves::firstDY() const {
  return _dys[_first];
}

void MouseMoves::removeFirst() {
  _first = slot(1);
  _count--;
}
