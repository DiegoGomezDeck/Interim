#include "LobbyCardShape.hpp"


LobbyCardShape::LobbyCardShape(double width, const PageSize& thumbnail, const PagePoint& textCorner, double sidePadding, double bottomPadding) :
  _width(width),
  _thumbnail(thumbnail),
  _textCorner(textCorner),
  _sidePadding(sidePadding),
  _bottomPadding(bottomPadding)
{
}

LobbyCardShape LobbyCardShape::upright(double width) {
  const double height = width * THUMBNAIL_PROPORTION;
  return LobbyCardShape(width, PageSize(width, height), PagePoint(SIDE_PADDING, height + TOP_PADDING), SIDE_PADDING, BOTTOM_PADDING);
}

LobbyCardShape LobbyCardShape::lying(double width) {
  return LobbyCardShape(width, PageSize(LYING_THUMBNAIL_WIDTH, LYING_THUMBNAIL_HEIGHT), PagePoint(LYING_THUMBNAIL_WIDTH + LYING_SIDE_PADDING, LYING_PADDING), LYING_SIDE_PADDING,
                        LYING_PADDING);
}

double LobbyCardShape::width() const {
  return _width;
}

PageRect LobbyCardShape::thumbnailFrame() const {
  return PageRect(PagePoint(0, 0), _thumbnail);
}

PagePoint LobbyCardShape::textCorner() const {
  return _textCorner;
}

double LobbyCardShape::bodyWidth() const {
  return _width - _textCorner.x() - _sidePadding;
}

double LobbyCardShape::bottomPadding() const {
  return _bottomPadding;
}
