#include "ScreenRows.hpp"

#include <algorithm>


ScreenRows::ScreenRows(int screens, int rows) :
  _screens(screens),
  _rows(rows)
{
}

std::vector<ScreenRows> ScreenRows::of(int screens) {
  std::vector<ScreenRows> arrangements;
  for (int rows = 1; rows <= screens; rows++) {
    arrangements.push_back(ScreenRows(screens, rows));
  }
  return arrangements;
}

int ScreenRows::rows() const {
  return _rows;
}

int ScreenRows::widest() const {
  return screensIn(0);
}

int ScreenRows::screensIn(int row) const {
  return _screens / _rows + (row < _screens % _rows ? 1 : 0);
}

double ScreenRows::zoomIn(const AltoPage& area, const TitlePlace& titles, const RowLanes& lanes) const {
  const double width  = area.rect().width() - (widest() + 1) * titles.gapBeside() - widest() * lanes.beside();
  const double height = area.rect().height() - (_rows + 1) * titles.gapAbove() - _rows * lanes.height();
  return std::min(width / (widest() * area.alto().width()), height / (_rows * area.alto().height()));
}

std::vector<PageRect> ScreenRows::spreadIn(const AltoPage& area, double zoom, const TitlePlace& titles, const RowLanes& lanes) const {
  const PageSize        screen = area.screenAt(zoom);
  const PageSize        titled(titles.spaceBeside() + screen.width() + lanes.beside(), lanes.above() + titles.spaceAbove() + screen.height() + lanes.below());
  const double          gapOfRows = gapAmong(area.rect().height(), titled.height(), _rows);
  std::vector<PageRect> frames;
  for (int row = 0; row < _rows; row++) {
    const double gap = gapAmong(area.rect().width(), titled.width(), screensIn(row));
    const double top = area.rect().minY() + gapOfRows + row * (titled.height() + gapOfRows) + lanes.above() + titles.spaceAbove();
    for (int column = 0; column < screensIn(row); column++) {
      const double left = area.rect().minX() + gap + column * (titled.width() + gap) + titles.spaceBeside();
      frames.push_back(area.placed(left, top, zoom));
    }
  }
  return frames;
}

double ScreenRows::gapAmong(double length, double titledLength, int screens) {
  return (length - screens * titledLength) / (screens + 1);
}
