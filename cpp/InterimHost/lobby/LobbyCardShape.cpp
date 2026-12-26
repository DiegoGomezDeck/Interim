#include "LobbyCardShape.hpp"

#include "display/FrameBuffer.hpp"

#include <algorithm>
#include <cmath>


LobbyCardShape::LobbyCardShape(const PageSize& size, const PageSize& thumbnail, const PageRect& panel, const PagePoint& bodyCorner, double sidePadding, double topPadding,
                               double bottomPadding) :
  _size(size),
  _thumbnail(thumbnail),
  _panel(panel),
  _bodyCorner(bodyCorner),
  _sidePadding(sidePadding),
  _topPadding(topPadding),
  _bottomPadding(bottomPadding)
{
}

double LobbyCardShape::altoScreenHeight(double width) {
  return std::round(width * FrameBuffer::HEIGHT / FrameBuffer::WIDTH);
}

LobbyCardShape LobbyCardShape::upright(double width, double bodyHeight) {
  const double   uncovered = std::max(std::round(width * LOWEST_UNCOVERED), altoScreenHeight(width) - bodyHeight);
  const PageSize size(width, uncovered + bodyHeight);
  return LobbyCardShape(size, size, PageRect(0, uncovered, width, bodyHeight), PagePoint(0, uncovered), SIDE_PADDING, TOP_PADDING, BOTTOM_PADDING);
}

LobbyCardShape LobbyCardShape::lying(double width, double bodyHeight) {
  return LobbyCardShape(PageSize(width, std::max(LYING_THUMBNAIL_HEIGHT, bodyHeight)), PageSize(LYING_THUMBNAIL_WIDTH, LYING_THUMBNAIL_HEIGHT), PageRect(0, 0, 0, 0),
                        PagePoint(LYING_THUMBNAIL_WIDTH, 0), LYING_SIDE_PADDING, LYING_PADDING, LYING_PADDING);
}

bool LobbyCardShape::isUpright() const {
  return _panel.width() > 0;
}

double LobbyCardShape::width() const {
  return _size.width();
}

double LobbyCardShape::height() const {
  return _size.height();
}

PageRect LobbyCardShape::thumbnailFrame() const {
  return PageRect(PagePoint(0, 0), _thumbnail);
}

PageRect LobbyCardShape::uncoveredThumbnailFrame() const {
  return PageRect(0, 0, _thumbnail.width(), _thumbnail.height() - _panel.height());
}

PageSize LobbyCardShape::thumbnailOf(const PageSize& screenshot) const {
  return isUpright() ? PageSize(width(), std::round(width() * screenshot.height() / screenshot.width())) : _thumbnail;
}

PageRect LobbyCardShape::panelFrame() const {
  return _panel;
}

double LobbyCardShape::panelBlur() const {
  return _panel.width() * PANEL_BLUR;
}

PagePoint LobbyCardShape::textCorner() const {
  return PagePoint(_bodyCorner.x() + _sidePadding, _bodyCorner.y() + _topPadding);
}

double LobbyCardShape::bodyWidth() const {
  return width() - _bodyCorner.x() - 2 * _sidePadding;
}

double LobbyCardShape::topPadding() const {
  return _topPadding;
}

double LobbyCardShape::bottomPadding() const {
  return _bottomPadding;
}
