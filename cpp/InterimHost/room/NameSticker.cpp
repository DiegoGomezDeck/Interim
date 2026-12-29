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

NameSticker::NameSticker(const PageRect& monitor) :
  _monitor(monitor),
  _unit(monitor.width() / MONITOR_WIDTH)
{
}

double NameSticker::labelHeight() const {
  return std::max(LABEL_HEIGHT * _unit, LEAST_LABEL);
}

PageRect NameSticker::label() const {
  return PageRect(_monitor.minX() + LABEL_SIDE * _unit, _monitor.minY() + LABEL_BOTTOM * _unit - labelHeight(), (MONITOR_WIDTH - 2 * LABEL_SIDE) * _unit, labelHeight());
}

double NameSticker::textSize() const {
  return std::min(LARGEST_TEXT, std::max(LEAST_TEXT, labelHeight() * TEXT_IN_LABEL));
}

PageRect NameSticker::place() const {
  const double top = std::min(_monitor.minY() + SCREEN_BOTTOM * _unit, label().minY());
  return PageRect(_monitor.minX(), top, _monitor.width(), std::max(FINGER, _monitor.minY() + MONITOR_HEIGHT * _unit - top));
}
