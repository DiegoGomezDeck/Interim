#include "CableRoute.hpp"


CableRoute::CableRoute(const std::vector<PageRect>& rows, const PageRect& around, bool isJoinedFirstAtTheLeft) :
  _rows(rows),
  _around(around),
  _isJoinedFirstAtTheLeft(isJoinedFirstAtTheLeft)
{
}

size_t CableRoute::last() const {
  return _rows.size() - 1;
}

bool CableRoute::isJoinedAtTheLeft(size_t upper) const {
  return (upper % 2 == 0) == _isJoinedFirstAtTheLeft;
}

bool CableRoute::isJoined(size_t row, bool atTheLeft) const {
  const bool isJoinedAbove = row > 0 && isJoinedAtTheLeft(row - 1) == atTheLeft;
  const bool isJoinedBelow = row < last() && isJoinedAtTheLeft(row) == atTheLeft;
  return isJoinedAbove || isJoinedBelow;
}

PageRect CableRoute::along(size_t row) const {
  const PageRect& free = _rows[row];
  const double    from = isJoined(row, true) ? _around.minX() : free.minX();
  const double    to   = isJoined(row, false) ? _around.maxX() : free.maxX();
  return PageRect(from, free.minY(), to - from, free.height());
}

PageRect CableRoute::downFrom(size_t upper) const {
  const double thickness = _rows[upper].height();
  const double left      = isJoinedAtTheLeft(upper) ? _around.minX() : _around.maxX() - thickness;
  return PageRect(left, _rows[upper].minY(), thickness, _rows[upper + 1].maxY() - _rows[upper].minY());
}

std::vector<PageRect> CableRoute::pieces() const {
  std::vector<PageRect> pieces;
  for (size_t row = 0; row < _rows.size(); row++) {
    pieces.push_back(along(row));
  }
  for (size_t upper = 0; upper + 1 < _rows.size(); upper++) {
    pieces.push_back(downFrom(upper));
  }
  return pieces;
}

std::vector<PageRect> CableRoute::terminators(double side) const {
  std::vector<PageRect> terminators;
  for (size_t row = 0; row < _rows.size(); row++) {
    const PageRect cable = along(row);
    const double   top   = cable.midY() - side / 2;
    if (!isJoined(row, true)) {
      terminators.push_back(PageRect(cable.minX(), top, side, side));
    }
    if (!isJoined(row, false)) {
      terminators.push_back(PageRect(cable.maxX() - side, top, side, side));
    }
  }
  return terminators;
}
