#include "ScreenGrid.hpp"

#include <cmath>


ScreenGrid::ScreenGrid(const PageRect& area, int, const PageSize& alto, double) :
  _area(area),
  _alto(alto)
{
}

PageRect ScreenGrid::frameOf(int) const {
  const PageSize size = fittingIn(_area.size());
  const double   left = _area.minX() + centringMargin(_area.width(), size.width());
  const double   top  = _area.minY() + centringMargin(_area.height(), size.height());
  return PageRect(left, top, size.width(), size.height());
}

PageSize ScreenGrid::fittingIn(const PageSize& cell) const {
  if (cell.width() * _alto.height() <= cell.height() * _alto.width()) {
    const double width = std::floor(cell.width());
    return PageSize(width, std::floor(width * _alto.height() / _alto.width()));
  }
  const double height = std::floor(cell.height());
  return PageSize(std::floor(height * _alto.width() / _alto.height()), height);
}

double ScreenGrid::centringMargin(double room, double length) {
  return std::floor((room - length) / 2);
}
