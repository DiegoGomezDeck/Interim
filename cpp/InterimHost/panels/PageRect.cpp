#include "PageRect.hpp"


PageRect::PageRect(double x, double y, double width, double height) :
  _corner(x, y),
  _size(width, height)
{
}

PageRect::PageRect(const PagePoint& corner, const PageSize& size) :
  _corner(corner),
  _size(size)
{
}

double PageRect::minX() const {
  return _corner.x();
}

double PageRect::minY() const {
  return _corner.y();
}

double PageRect::maxX() const {
  return minX() + width();
}

double PageRect::maxY() const {
  return minY() + height();
}

double PageRect::midX() const {
  return minX() + width() / 2;
}

double PageRect::midY() const {
  return minY() + height() / 2;
}

double PageRect::width() const {
  return _size.width();
}

double PageRect::height() const {
  return _size.height();
}

PageSize PageRect::size() const {
  return _size;
}

bool PageRect::contains(const PagePoint& point) const {
  return point.x() >= minX() && point.x() < maxX() && point.y() >= minY() && point.y() < maxY();
}

bool PageRect::meets(const PageRect& other) const {
  return minX() < other.maxX() && other.minX() < maxX() && minY() < other.maxY() && other.minY() < maxY();
}

bool PageRect::operator==(const PageRect& other) const {
  return _corner == other._corner && width() == other.width() && height() == other.height();
}
