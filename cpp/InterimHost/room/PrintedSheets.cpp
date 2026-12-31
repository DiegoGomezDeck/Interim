#include "PrintedSheets.hpp"

#include <algorithm>


PrintedSheets::PrintedSheets(int machine, const PageRect& mark, bool hasBox, const PageRect& box, const PageRect& lastSheet, double step) :
  _machine(machine),
  _mark(mark),
  _hasBox(hasBox),
  _box(box),
  _lastSheet(lastSheet),
  _step(step)
{
}

PrintedSheets PrintedSheets::ofADover(int machine, const PageRect& dover) {
  const double   unit   = dover.width() / DOVER_WIDTH;
  const double   middle = dover.minX() + MIDDLE * unit;
  const double   width  = std::max(LEAST_MARK, MARK_WIDTH * unit);
  const double   height = width * MARK_SHAPE;
  const PageRect mark(middle - width / 2, dover.minY() + MARK_FOOT * unit - height, width, height);
  const PageRect box(middle - BOX_WIDTH / 2 * unit, dover.minY() + BOX_TOP * unit, BOX_WIDTH * unit, BOX_HEIGHT * unit);
  const PageRect lastSheet(middle - SHEET_WIDTH / 2 * unit, dover.minY() + SHEET_TOP * unit, SHEET_WIDTH * unit, SHEET_HEIGHT * unit);
  return PrintedSheets(machine, mark, true, box, lastSheet, STEP * unit);
}

PrintedSheets PrintedSheets::ofAnIcon(int machine, const PageRect& icon) {
  return PrintedSheets(machine, PageRect(icon.minX() - BEFORE_ICON, icon.minY() - OVER_ICON, ICON_MARK, ICON_MARK * MARK_SHAPE), false, icon, icon, 0);
}

int PrintedSheets::machine() const {
  return _machine;
}

const PageRect& PrintedSheets::mark() const {
  return _mark;
}

bool PrintedSheets::hasBox() const {
  return _hasBox;
}

const PageRect& PrintedSheets::box() const {
  return _box;
}

std::vector<PageRect> PrintedSheets::piled(int sheets) const {
  std::vector<PageRect> pile;
  if (_hasBox) {
    for (int above = std::min(sheets, MOST_PILED) - 1; above >= 0; above--) {
      pile.push_back(PageRect(_lastSheet.minX(), _lastSheet.minY() - above * _step, _lastSheet.width(), _lastSheet.height()));
    }
  }
  return pile;
}

PageRect PrintedSheets::withRoomForAFinger(const PageRect& rect) {
  const double width  = std::max(FINGER, rect.width());
  const double height = std::max(FINGER, rect.height());
  return PageRect(rect.midX() - width / 2, rect.midY() - height / 2, width, height);
}

PageRect PrintedSheets::button() const {
  const double left = std::min(_mark.minX(), _box.minX());
  const double top  = std::min(_mark.minY(), _box.minY());
  return withRoomForAFinger(PageRect(left, top, std::max(_mark.maxX(), _box.maxX()) - left, std::max(_mark.maxY(), _box.maxY()) - top));
}

bool PrintedSheets::operator==(const PrintedSheets& other) const {
  return _machine == other._machine && _mark == other._mark && _hasBox == other._hasBox && _box == other._box && _lastSheet == other._lastSheet && _step == other._step;
}
