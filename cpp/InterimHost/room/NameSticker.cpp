#include "NameSticker.hpp"

#include <algorithm>


static const double MONITOR_WIDTH  = 310;
static const double SCREEN_BOTTOM  = 325;
static const double MONITOR_HEIGHT = 385;
static const double LABEL_SIDE     = 10;
static const double LABEL_HEIGHT   = 27;
static const double LABEL_BOTTOM   = 381;
static const double LEAST_LABEL    = 15;
static const double TEXT_IN_LABEL  = 0.62;
static const double LEAST_TEXT     = 10.5;
static const double LARGEST_TEXT   = 15;
static const double FINGER         = 44;
static const double LEAST_ARROWS   = 150;
static const double ICON_WIDTH     = 24;
static const double LEAST_ICON     = 20;
static const double LARGEST_ICON   = 34;
static const double ICON_INSET     = 40;
static const double ICON_GAP       = 4;

NameSticker::NameSticker(const PageRect& monitor) :
  _monitor(monitor),
  _unit(monitor.width() / MONITOR_WIDTH)
{
}

double NameSticker::labelHeight() const {
  return std::max(LABEL_HEIGHT * _unit, LEAST_LABEL);
}

double NameSticker::labelWidth() const {
  return hasArrows() ? _monitor.width() - 2 * (iconInset() + iconSize() / 2 + ICON_GAP) : (MONITOR_WIDTH - 2 * LABEL_SIDE) * _unit;
}

PageRect NameSticker::label() const {
  return PageRect(_monitor.midX() - labelWidth() / 2, _monitor.minY() + LABEL_BOTTOM * _unit - labelHeight(), labelWidth(), labelHeight());
}

double NameSticker::textSize() const {
  return std::min(LARGEST_TEXT, std::max(LEAST_TEXT, labelHeight() * TEXT_IN_LABEL));
}

PageRect NameSticker::place() const {
  const double top = std::min(_monitor.minY() + SCREEN_BOTTOM * _unit, label().minY());
  return PageRect(_monitor.minX(), top, _monitor.width(), std::max(FINGER, _monitor.minY() + MONITOR_HEIGHT * _unit - top));
}

bool NameSticker::hasArrows() const {
  return _monitor.width() >= LEAST_ARROWS;
}

double NameSticker::iconSize() const {
  return std::clamp(ICON_WIDTH * _unit, LEAST_ICON, LARGEST_ICON);
}

double NameSticker::iconInset() const {
  return std::max(ICON_INSET * _unit, FINGER / 2);
}

PageRect NameSticker::iconAt(double middle) const {
  return PageRect(middle - iconSize() / 2, label().midY() - iconSize() / 2, iconSize(), iconSize());
}

PageRect NameSticker::fingerAt(double middle) const {
  return PageRect(middle - FINGER / 2, place().minY(), FINGER, place().height());
}

PageRect NameSticker::enlargeIcon() const {
  return iconAt(_monitor.maxX() - iconInset());
}

PageRect NameSticker::enlargePlace() const {
  return fingerAt(_monitor.maxX() - iconInset());
}

PageRect NameSticker::reduceIcon() const {
  return iconAt(_monitor.minX() + iconInset());
}

PageRect NameSticker::reducePlace() const {
  return fingerAt(_monitor.minX() + iconInset());
}
