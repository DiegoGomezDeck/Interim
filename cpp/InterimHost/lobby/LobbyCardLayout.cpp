#include "LobbyCardLayout.hpp"

#include "SharedConversions.hpp"


LobbyCardLayout::LobbyCardLayout(const LobbyCardShape& shape, const std::vector<double>& textHeights, double traitsHeight) :
  _shape(shape),
  _textHeights(textHeights),
  _traitsHeight(traitsHeight)
{
}

double LobbyCardLayout::withGap(double height) {
  return height > 0 ? height + GAP : 0;
}

double LobbyCardLayout::textTop(int text) const {
  double top = _shape.textCorner().y();
  for (int above = 0; above < text; above++) {
    top += withGap(_textHeights.at(SharedConversions::toIndex(above)));
  }
  return top;
}

double LobbyCardLayout::textsHeight() const {
  return textTop(SharedConversions::toInt(_textHeights.size())) - _shape.textCorner().y();
}

double LobbyCardLayout::bodyHeight() const {
  return _shape.topPadding() + textsHeight() + GAP_OVER_TRAITS + _traitsHeight + _shape.bottomPadding();
}

PageRect LobbyCardLayout::textFrame(int text) const {
  return PageRect(_shape.textCorner().x(), textTop(text), _shape.bodyWidth(), _textHeights.at(SharedConversions::toIndex(text)));
}

PageRect LobbyCardLayout::traitsFrame() const {
  return PageRect(_shape.textCorner().x(), _shape.height() - _shape.bottomPadding() - _traitsHeight, _shape.bodyWidth(), _traitsHeight);
}
