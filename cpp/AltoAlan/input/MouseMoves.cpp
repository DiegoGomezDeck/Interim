#include "MouseMoves.hpp"


MouseMoves::MouseMoves() :
  _first(0),
  _count(0)
{
}

bool MouseMoves::isEmpty() const {
  return _count == 0;
}

void MouseMoves::add(int dx, int dy) {
  _dxs[_first + _count] = dx;
  _dys[_first + _count] = dy;
  _count++;
}

int MouseMoves::firstDX() const {
  return _dxs[_first];
}

int MouseMoves::firstDY() const {
  return _dys[_first];
}

void MouseMoves::removeFirst() {
  _first++;
  _count--;
}
