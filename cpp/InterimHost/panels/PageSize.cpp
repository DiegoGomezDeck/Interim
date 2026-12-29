#include "PageSize.hpp"


PageSize::PageSize(double width, double height) :
  _width(width),
  _height(height)
{
}

double PageSize::width() const {
  return _width;
}

double PageSize::height() const {
  return _height;
}

bool PageSize::operator==(const PageSize& other) const {
  return _width == other._width && _height == other._height;
}
