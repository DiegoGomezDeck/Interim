#include "GroupColumn.hpp"

#include <algorithm>


GroupColumn::GroupColumn(const std::vector<AltoGroup>& groups, double zoom) :
  _groups(groups),
  _zoom(zoom),
  _left(0),
  _right(0)
{
  for (const AltoGroup& group : _groups) {
    _left  = std::max(_left, group.left().leastAt(_zoom));
    _right = std::max(_right, group.right().leastAt(_zoom));
  }
}

double GroupColumn::moreFor(double width, double widest, double spare) {
  return std::max(0.0, std::min(spare, widest - width));
}

double GroupColumn::widen(double spare) {
  double widestLeft  = 0;
  double widestRight = 0;
  for (const AltoGroup& group : _groups) {
    widestLeft  = std::max(widestLeft, group.left().widestAt(_zoom));
    widestRight = std::max(widestRight, group.right().widestAt(_zoom));
  }
  const double moreLeft  = moreFor(_left, widestLeft, spare);
  const double moreRight = moreFor(_right, widestRight, spare - moreLeft);
  _left += moreLeft;
  _right += moreRight;
  return spare - moreLeft - moreRight;
}

double GroupColumn::width() const {
  return _left + _right;
}

PageRect GroupColumn::placeOf(const AltoGroup& group, double left, double top) const {
  const double before = group.left().within(_left, _zoom);
  return PageRect(left + _left - before, top, before + group.right().within(_right, _zoom), group.heightAt(_zoom));
}
