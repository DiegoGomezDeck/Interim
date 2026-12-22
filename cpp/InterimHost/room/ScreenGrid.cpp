#include "ScreenGrid.hpp"

#include <algorithm>
#include <cmath>


ScreenGrid::ScreenGrid(const PageRect& area, int screens, const PageSize& alto, double gap, double caption) :
  _area(area),
  _screens(screens),
  _alto(alto),
  _gap(gap),
  _caption(caption),
  _columns(widestColumns()),
  _screen(screenIn(_columns))
{
}

int ScreenGrid::widestColumns() const {
  int widest = 1;
  for (int columns = 2; columns <= _screens; columns++) {
    if (screenIn(columns).width() > screenIn(widest).width()) {
      widest = columns;
    }
  }
  return widest;
}

int ScreenGrid::rowsOf(int columns) const {
  return (_screens + columns - 1) / columns;
}

PageSize ScreenGrid::screenIn(int columns) const {
  return fittingIn(PageSize(shareOf(_area.width(), columns), shareOf(_area.height(), rowsOf(columns)) - _caption));
}

double ScreenGrid::shareOf(double length, int parts) const {
  return (length - (parts - 1) * _gap) / parts;
}

int ScreenGrid::columns() const {
  return _columns;
}

int ScreenGrid::rows() const {
  return rowsOf(_columns);
}

PageRect ScreenGrid::frameOf(int screen) const {
  const int    row    = screen / _columns;
  const int    column = screen % _columns;
  const double left   = _area.minX() + centringMargin(_area.width(), lengthOf(_screen.width(), screensInRow(row)));
  const double top    = _area.minY() + centringMargin(_area.height(), lengthOf(captionedHeight(), rows()));
  return PageRect(left + column * (_screen.width() + _gap), top + row * (captionedHeight() + _gap), _screen.width(), _screen.height());
}

PageRect ScreenGrid::captionOf(int screen) const {
  const PageRect frame = frameOf(screen);
  return PageRect(frame.minX(), frame.maxY(), frame.width(), _caption);
}

double ScreenGrid::captionedHeight() const {
  return _screen.height() + _caption;
}

std::optional<int> ScreenGrid::screenAt(const PagePoint& point) const {
  for (int screen = 0; screen < _screens; screen++) {
    if (frameOf(screen).contains(point) || captionOf(screen).contains(point)) {
      return screen;
    }
  }
  return std::nullopt;
}

int ScreenGrid::screensInRow(int row) const {
  return std::min(_columns, _screens - row * _columns);
}

double ScreenGrid::lengthOf(double screenLength, int count) const {
  return count * screenLength + (count - 1) * _gap;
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
