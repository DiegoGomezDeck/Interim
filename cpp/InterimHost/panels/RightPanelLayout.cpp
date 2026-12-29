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
  return PageRect(-GRIP, 0, _width + GRIP, tileFrame(_tiles - 1).maxY() + BOTTOM);
}

PageRect RightPanelLayout::closeFrame() const {
  return PageRect(0, TOP, CLOSE, CLOSE);
}

PageRect RightPanelLayout::nameFrame() const {
  const double left = closeFrame().maxX() + NAME_GAP;
  return PageRect(left, TOP, innerWidth() - left, CLOSE);
}

PageRect RightPanelLayout::tileFrame(int tile) const {
  const int    first   = tilesInTheFirstRow();
  const int    row     = tile / first;
  const int    column  = tile % first;
  const int    columns = row == 0 ? first : _tiles - first;
  const double width   = (innerWidth() - (columns - 1) * TILE_GAP) / columns;
  return PageRect(column * (width + TILE_GAP), closeFrame().maxY() + TILE_GAP + row * (TILE_HEIGHT + TILE_GAP), width, TILE_HEIGHT);
}

int RightPanelLayout::rows() const {
  return _tiles > MOST_IN_ROW ? 2 : 1;
}

int RightPanelLayout::tilesInTheFirstRow() const {
  return (_tiles + rows() - 1) / rows();
}

PageRect RightPanelLayout::partsArea(double height) const {
  const double top = headerFrame().maxY() + MARGIN;
  return PageRect(0, top, innerWidth(), height - top - MARGIN);
}
