#include "LobbyCardLayout.hpp"

#include <algorithm>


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
    top += withGap(_textHeights.at(static_cast<size_t>(above)));
  }
  return top;
}

double LobbyCardLayout::textsBottom() const {
  return textTop(static_cast<int>(_textHeights.size()));
}

double LobbyCardLayout::height() const {
  return std::max(_shape.thumbnailFrame().height(), textsBottom() + GAP_OVER_TRAITS + _traitsHeight + _shape.bottomPadding());
}

PageRect LobbyCardLayout::textFrame(int text) const {
  return PageRect(_shape.textCorner().x(), textTop(text), _shape.bodyWidth(), _textHeights.at(static_cast<size_t>(text)));
}

PageRect LobbyCardLayout::traitsFrame(double cardHeight) const {
  return PageRect(_shape.textCorner().x(), cardHeight - _shape.bottomPadding() - _traitsHeight, _shape.bodyWidth(), _traitsHeight);
}
