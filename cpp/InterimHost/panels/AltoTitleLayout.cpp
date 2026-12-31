#include "AltoTitleLayout.hpp"

#include "SharedConversions.hpp"

#include <algorithm>


AltoTitleLayout::AltoTitleLayout(const PageSize& title, double nameLength) :
  _title(title),
  _nameLength(nameLength),
  _hasBothArrows(false)
{
}

AltoTitleLayout::AltoTitleLayout(const PageSize& title, double nameLength, bool hasBothArrows) :
  _title(title),
  _nameLength(nameLength),
  _hasBothArrows(hasBothArrows)
{
}

double AltoTitleLayout::iconsLength() const {
  return _hasBothArrows ? 2 * ICON_LENGTH : ICON_LENGTH;
}

bool AltoTitleLayout::showsTheIcons() const {
  return _title.width() > LONGEST_THUMBNAIL;
}

bool AltoTitleLayout::showsTheSpeed() const {
  return _title.width() > LONGEST_WITH_NO_SPEED;
}

double AltoTitleLayout::padding() const {
  return showsTheIcons() ? PADDING : THUMBNAIL_PADDING;
}

int AltoTitleLayout::bars() const {
  const double withoutBars = PADDING + _nameLength + PADDING + SPEED_PADDING + FIGURE_GAP + FIGURE_LENGTH + SPEED_PADDING + iconsLength();
  const double free        = _title.width() - withoutBars;
  return showsTheSpeed() ? std::clamp(SharedConversions::truncated((free + BAR_GAP) / (BAR_WIDTH + BAR_GAP)), 0, MOST_BARS) : 0;
}

double AltoTitleLayout::barsLength() const {
  return std::max(0.0, bars() * (BAR_WIDTH + BAR_GAP) - BAR_GAP);
}

double AltoTitleLayout::speedLength() const {
  if (!showsTheSpeed()) {
    return 0;
  }
  return SPEED_PADDING + (bars() > 0 ? barsLength() + FIGURE_GAP : 0) + FIGURE_LENGTH + SPEED_PADDING;
}

double AltoTitleLayout::speedHeight() const {
  return _title.height() - 2 * SPEED_MARGIN;
}

PageRect AltoTitleLayout::nameFrame() const {
  return PageRect(padding(), 0, std::max(0.0, speedFrame().minX() - 2 * padding()), _title.height());
}

int AltoTitleLayout::nameLines() const {
  return _title.width() > LONGEST_WITH_TWO_LINES ? 1 : 2;
}

PageRect AltoTitleLayout::linesFrame() const {
  const double start = showsTheIcons() ? CARD_ICON_LENGTH : 0;
  return PageRect(start, 0, std::max(0.0, nameFrame().width() - start), _title.height());
}

PageRect AltoTitleLayout::speedFrame() const {
  return PageRect(reduceFrame().minX() - speedLength(), SPEED_MARGIN, speedLength(), speedHeight());
}

PageRect AltoTitleLayout::barsFrame() const {
  return PageRect(SPEED_PADDING, (speedHeight() - BARS_HEIGHT) / 2, barsLength(), BARS_HEIGHT);
}

PageRect AltoTitleLayout::figureFrame() const {
  return PageRect(speedLength() - SPEED_PADDING - FIGURE_LENGTH, 0, FIGURE_LENGTH, speedHeight());
}

PageRect AltoTitleLayout::aloneFrame() const {
  const double length = showsTheIcons() ? ICON_LENGTH : 0;
  return PageRect(_title.width() - length, 0, length, _title.height());
}

PageRect AltoTitleLayout::reduceFrame() const {
  const PageRect alone  = aloneFrame();
  const double   length = _hasBothArrows ? alone.width() : 0;
  return PageRect(alone.minX() - length, 0, length, _title.height());
}

PageRect AltoTitleLayout::borderFrame(double width) const {
  return PageRect(-width, -width, _title.width() + 2 * width, _title.height() + width);
}
