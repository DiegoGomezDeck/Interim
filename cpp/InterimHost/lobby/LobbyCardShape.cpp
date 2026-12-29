#include "LobbyCardShape.hpp"

#include "display/FrameBuffer.hpp"
#include "SharedMath.hpp"

#include <algorithm>


LobbyCardShape::LobbyCardShape(double width, double bodyHeight, double sidePadding, double topPadding, double bottomPadding, bool showsDescription) :
  _size(width, uncoveredHeight(width, bodyHeight) + bodyHeight),
  _panel(0, uncoveredHeight(width, bodyHeight), width, bodyHeight),
  _sidePadding(sidePadding),
  _topPadding(topPadding),
  _bottomPadding(bottomPadding),
  _showsDescription(showsDescription)
{
}

double LobbyCardShape::altoScreenHeight(double width) {
  return SharedMath::round(width * FrameBuffer::HEIGHT / FrameBuffer::WIDTH);
}

double LobbyCardShape::uncoveredHeight(double width, double bodyHeight) {
  return std::max(SharedMath::round(width * LOWEST_UNCOVERED), altoScreenHeight(width) - bodyHeight);
}

LobbyCardShape LobbyCardShape::large(double width, double bodyHeight) {
  return LobbyCardShape(width, bodyHeight, SIDE_PADDING, TOP_PADDING, BOTTOM_PADDING, true);
}

LobbyCardShape LobbyCardShape::small(double width, double bodyHeight) {
  return LobbyCardShape(width, bodyHeight, SMALL_SIDE_PADDING, SMALL_TOP_PADDING, SMALL_BOTTOM_PADDING, false);
}

bool LobbyCardShape::showsDescription() const {
  return _showsDescription;
}

double LobbyCardShape::width() const {
  return _size.width();
}

double LobbyCardShape::height() const {
  return _size.height();
}

PageRect LobbyCardShape::thumbnailFrame() const {
  return PageRect(PagePoint(0, 0), _size);
}

PageRect LobbyCardShape::uncoveredThumbnailFrame() const {
  return PageRect(0, 0, width(), height() - _panel.height());
}

PageSize LobbyCardShape::thumbnailOf(const PageSize& screenshot) const {
  return PageSize(width(), SharedMath::round(width() * screenshot.height() / screenshot.width()));
}

PageRect LobbyCardShape::panelFrame() const {
  return _panel;
}

double LobbyCardShape::panelBlur() const {
  return width() * PANEL_BLUR;
}

PagePoint LobbyCardShape::textCorner() const {
  return PagePoint(_sidePadding, uncoveredThumbnailFrame().height() + _topPadding);
}

double LobbyCardShape::bodyWidth() const {
  return width() - 2 * _sidePadding;
}

double LobbyCardShape::topPadding() const {
  return _topPadding;
}

double LobbyCardShape::bottomPadding() const {
  return _bottomPadding;
}
