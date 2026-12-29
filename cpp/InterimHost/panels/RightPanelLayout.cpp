#include "RightPanelLayout.hpp"


RightPanelLayout::RightPanelLayout(const PageSize& panel, int tiles, double buttonReach) :
  _panel(panel),
  _tiles(tiles),
  _buttonReach(buttonReach)
{
}

double RightPanelLayout::innerWidth() const {
  return _panel.width() - MARGIN;
}

PageRect RightPanelLayout::headerFrame() const {
  return PageRect(-GRIP, 0, _panel.width() + GRIP, tileFrame(_tiles - 1).maxY() + BOTTOM);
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
  return PageRect(column * (width + TILE_GAP), closeFrame().maxY() + TILE_GAP + row * (tileHeight() + TILE_GAP), width, tileHeight());
}

int RightPanelLayout::rows() const {
  return _tiles > MOST_IN_ROW ? 2 : 1;
}

int RightPanelLayout::tilesInTheFirstRow() const {
  return (_tiles + rows() - 1) / rows();
}

double RightPanelLayout::tileHeight() const {
  return _panel.height() <= LOW_PANEL ? LOW_TILE_HEIGHT : TILE_HEIGHT;
}

PageRect RightPanelLayout::scrollFrame() const {
  const double top = headerFrame().maxY();
  return PageRect(0, top, _panel.width(), _panel.height() - top);
}

PageRect RightPanelLayout::partsArea() const {
  return PageRect(0, MARGIN, innerWidth(), scrollFrame().height() - 2 * MARGIN - (hasPlaceForTheButton() ? _buttonReach : 0));
}

bool RightPanelLayout::hasPlaceForTheButton() const {
  return _buttonReach <= scrollFrame().height();
}
