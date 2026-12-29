#include "WrappedRows.hpp"

#include "SharedConversions.hpp"

#include <algorithm>


WrappedRows::WrappedRows(double width, const std::vector<PageSize>& sizes) :
  _width(width),
  _frames(),
  _rowTop(0),
  _rowHeight(0),
  _rowStart(0)
{
  for (const PageSize& size : sizes) {
    place(PageSize(std::min(size.width(), _width), size.height()));
  }
  centerRow();
}

double WrappedRows::leftForNext() const {
  return _frames.size() == _rowStart ? 0 : _frames.back().maxX() + GAP;
}

void WrappedRows::place(const PageSize& size) {
  if (leftForNext() + size.width() > _width) {
    startRow();
  }
  _frames.push_back(PageRect(PagePoint(leftForNext(), _rowTop), size));
  _rowHeight = std::max(_rowHeight, size.height());
}

void WrappedRows::startRow() {
  centerRow();
  _rowTop   += _rowHeight + GAP;
  _rowHeight = 0;
  _rowStart  = _frames.size();
}

void WrappedRows::centerRow() {
  for (size_t index = _rowStart; index < _frames.size(); index++) {
    const PageRect& frame = _frames[index];
    _frames[index]        = PageRect(PagePoint(frame.minX(), _rowTop + (_rowHeight - frame.height()) / 2), frame.size());
  }
}

PageRect WrappedRows::frameOf(int index) const {
  return _frames.at(SharedConversions::toIndex(index));
}

double WrappedRows::height() const {
  return _rowTop + _rowHeight;
}
