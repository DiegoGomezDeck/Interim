#include "AltoCardLayout.hpp"

#include <algorithm>


double AltoCardLayout::widthIn(double pageWidth) {
  return std::min(WIDTH, pageWidth - INSETS);
}

AltoCardLayout::AltoCardLayout(double width, double statusHeight, int tiles) :
  _width(width),
  _statusHeight(statusHeight),
  _tiles(tiles)
{
}

double AltoCardLayout::textsHeight() const {
  return std::max(CLOSE, NAME_HEIGHT + _statusHeight);
}

double AltoCardLayout::partsTop() const {
  return headerFrame().maxY() + MARGIN;
}

double AltoCardLayout::heightWith(double partsHeight, double available) const {
  return std::min(available, partsTop() + partsHeight + MARGIN);
}

PageRect AltoCardLayout::headerFrame() const {
  return PageRect(0, 0, _width, tileFrame(0).maxY() + BOTTOM);
}

PageRect AltoCardLayout::closeFrame() const {
  return PageRect(MARGIN, TOP, CLOSE, CLOSE);
}

PageRect AltoCardLayout::nameFrame() const {
  const double left = closeFrame().maxX() + NAME_GAP;
  return PageRect(left, TOP + (textsHeight() - NAME_HEIGHT - _statusHeight) / 2, _width - MARGIN - left, NAME_HEIGHT);
}

PageRect AltoCardLayout::statusFrame() const {
  const PageRect name = nameFrame();
  return PageRect(name.minX(), name.maxY(), name.width(), _statusHeight);
}

PageRect AltoCardLayout::tileFrame(int tile) const {
  const double width = (_width - 2 * MARGIN - (_tiles - 1) * TILE_GAP) / _tiles;
  return PageRect(MARGIN + tile * (width + TILE_GAP), TOP + textsHeight() + TILE_GAP, width, TILE_HEIGHT);
}

PageRect AltoCardLayout::partsFrame(double height) const {
  return PageRect(MARGIN, partsTop(), _width - 2 * MARGIN, std::max(0.0, height - partsTop() - MARGIN));
}
