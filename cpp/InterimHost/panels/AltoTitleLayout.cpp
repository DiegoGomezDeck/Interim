#include "AltoTitleLayout.hpp"

#include <algorithm>


AltoTitleLayout::AltoTitleLayout(const PageSize& title, double nameLength) :
  _title(title),
  _nameLength(nameLength)
{
}

double AltoTitleLayout::speedLength(bool withBars) {
  return SPEED_PADDING + (withBars ? BARS_LENGTH + SPEED_PADDING : 0) + FIGURE_LENGTH + SPEED_PADDING;
}

double AltoTitleLayout::wholeLength(double nameLength, bool withBars) {
  return PADDING + nameLength + PADDING + speedLength(withBars) + ICON_LENGTH;
}

double AltoTitleLayout::lengthFor(double nameLength, double available) {
  const double withBars = wholeLength(nameLength, true);
  return withBars <= available ? withBars : std::min(wholeLength(nameLength, false), available);
}

bool AltoTitleLayout::showsBars() const {
  return wholeLength(_nameLength, true) <= _title.width();
}

double AltoTitleLayout::nameLength() const {
  return std::max(0.0, std::min(_nameLength, _title.width() - wholeLength(0, showsBars())));
}

PageRect AltoTitleLayout::nameFrame() const {
  return PageRect(PADDING, 0, nameLength(), _title.height());
}

PageRect AltoTitleLayout::speedFrame() const {
  return PageRect(PADDING + nameLength() + PADDING, 0, speedLength(showsBars()), _title.height());
}

PageRect AltoTitleLayout::barsFrame() const {
  return PageRect(SPEED_PADDING, BARS_MARGIN, showsBars() ? BARS_LENGTH : 0, _title.height() - 2 * BARS_MARGIN);
}

PageRect AltoTitleLayout::figureFrame() const {
  return PageRect(speedFrame().width() - SPEED_PADDING - FIGURE_LENGTH, 0, FIGURE_LENGTH, _title.height());
}

PageRect AltoTitleLayout::aloneFrame() const {
  return PageRect(_title.width() - ICON_LENGTH, 0, ICON_LENGTH, _title.height());
}
