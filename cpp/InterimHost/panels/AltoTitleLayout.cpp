#include "AltoTitleLayout.hpp"

#include <algorithm>


AltoTitleLayout::AltoTitleLayout(const PageSize& title, double nameLength) :
  _title(title),
  _nameLength(nameLength)
{
}

int AltoTitleLayout::bars() const {
  const double withoutBars = PADDING + _nameLength + PADDING + SPEED_PADDING + FIGURE_LENGTH + SPEED_PADDING + ICON_LENGTH;
  const double free        = _title.width() - withoutBars - SPEED_PADDING;
  return std::clamp(static_cast<int>((free + BAR_GAP) / (BAR_WIDTH + BAR_GAP)), 0, MOST_BARS);
}

double AltoTitleLayout::barsLength() const {
  return std::max(0.0, bars() * (BAR_WIDTH + BAR_GAP) - BAR_GAP);
}

double AltoTitleLayout::speedLength() const {
  return SPEED_PADDING + (bars() > 0 ? barsLength() + SPEED_PADDING : 0) + FIGURE_LENGTH + SPEED_PADDING;
}

PageRect AltoTitleLayout::nameFrame() const {
  return PageRect(PADDING, 0, std::max(0.0, speedFrame().minX() - 2 * PADDING), _title.height());
}

PageRect AltoTitleLayout::speedFrame() const {
  return PageRect(aloneFrame().minX() - speedLength(), 0, speedLength(), _title.height());
}

PageRect AltoTitleLayout::barsFrame() const {
  return PageRect(SPEED_PADDING, BARS_MARGIN, barsLength(), _title.height() - 2 * BARS_MARGIN);
}

PageRect AltoTitleLayout::figureFrame() const {
  return PageRect(speedLength() - SPEED_PADDING - FIGURE_LENGTH, 0, FIGURE_LENGTH, _title.height());
}

PageRect AltoTitleLayout::aloneFrame() const {
  return PageRect(_title.width() - ICON_LENGTH, 0, ICON_LENGTH, _title.height());
}
