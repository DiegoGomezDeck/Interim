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

double GroupColumn::widened(double width, double widest, double* spare) {
  const double more = std::max(0.0, std::min(*spare, widest - width));
  *spare -= more;
  return width + more;
}

void GroupColumn::widen(double* spare) {
  double widestLeft  = 0;
  double widestRight = 0;
  for (const AltoGroup& group : _groups) {
    widestLeft  = std::max(widestLeft, group.left().widestAt(_zoom));
    widestRight = std::max(widestRight, group.right().widestAt(_zoom));
  }
  _left  = widened(_left, widestLeft, spare);
  _right = widened(_right, widestRight, spare);
}

double GroupColumn::width() const {
  return _left + _right;
}

PageRect GroupColumn::placeOf(const AltoGroup& group, double left, double top) const {
  const double before = group.left().within(_left, _zoom);
  return PageRect(left + _left - before, top, before + group.right().within(_right, _zoom), group.heightAt(_zoom));
}
