#include "RightPanelLayout.hpp"


RightPanelLayout::RightPanelLayout(double width, int tiles) :
  _width(width),
  _tiles(tiles)
{
}

double RightPanelLayout::innerWidth() const {
  return _width - MARGIN;
}

PageRect RightPanelLayout::headerFrame() const {
  return PageRect(-GRIP, 0, _width + GRIP, tileFrame(0).maxY() + BOTTOM);
}

PageRect RightPanelLayout::closeFrame() const {
  return PageRect(0, TOP, CLOSE, CLOSE);
}

PageRect RightPanelLayout::nameFrame() const {
  const double left = closeFrame().maxX() + NAME_GAP;
  return PageRect(left, TOP, innerWidth() - left, CLOSE);
}

PageRect RightPanelLayout::tileFrame(int tile) const {
  const double width = (innerWidth() - (_tiles - 1) * TILE_GAP) / _tiles;
  return PageRect(tile * (width + TILE_GAP), closeFrame().maxY() + TILE_GAP, width, TILE_HEIGHT);
}

PageRect RightPanelLayout::partsArea(double height) const {
  const double top = headerFrame().maxY() + MARGIN;
  return PageRect(0, top, innerWidth(), height - top - MARGIN);
}
