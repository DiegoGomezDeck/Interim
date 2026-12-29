#include "SpreadingWidth.hpp"

#include <algorithm>


SpreadingWidth::SpreadingWidth(double least, double way, double gap) :
  _least(least),
  _way(way),
  _gap(gap)
{
}

SpreadingWidth SpreadingWidth::none() {
  return SpreadingWidth(0, 0, 0);
}

SpreadingWidth SpreadingWidth::fixed(double width) {
  return SpreadingWidth(width, 0, 0);
}

SpreadingWidth SpreadingWidth::from(double least, double way, double gap) {
  return SpreadingWidth(least, way, gap);
}

bool SpreadingWidth::isNone() const {
  return _least == 0 && !spreads();
}

bool SpreadingWidth::spreads() const {
  return _way > 0;
}

double SpreadingWidth::least() const {
  return _least;
}

double SpreadingWidth::leastAt(double zoom) const {
  return _least * zoom;
}

double SpreadingWidth::widestAt(double zoom) const {
  return (_least + _way) * zoom + _gap;
}

double SpreadingWidth::within(double room, double zoom) const {
  return std::max(leastAt(zoom), std::min(room, widestAt(zoom)));
}
