#include "DoverPlace.hpp"

#include "room/DeviceDrawing.hpp"
#include "room/DrawingColors.hpp"

#include <algorithm>


DoverPlace::DoverPlace(const AltoFrames& alto, AltoPortrait portrait, bool hasFurniture) :
  _alto(alto),
  _portrait(portrait),
  _hasFurniture(hasFurniture),
  _unit(alto.monitor().width() / MONITOR_WIDTH)
{
}

double DoverPlace::scaleIn(AltoPortrait portrait) {
  return portrait == AltoPortrait::WHOLE ? 0.5 : 0.4;
}

double DoverPlace::shownBy(bool hasFurniture) {
  return hasFurniture ? SHOWN_BY_FURNITURE : SHOWN_ALONE;
}

AltoGroup DoverPlace::behind(const PageSize& alto, AltoPortrait portrait, bool hasFurniture) {
  const double bodyWidth = portrait == AltoPortrait::WHOLE ? 564 : 554;
  const double dover     = alto.width() * WIDTH * scaleIn(portrait) / bodyWidth;
  const double shown     = shownBy(hasFurniture);
  return AltoGroup::thatSpreads(PageSize(alto.width() * shown, alto.height()), alto.width() * (1 - shown) + dover, GAP);
}

AltoGroup DoverPlace::under(const PageSize& alto) {
  return AltoGroup::withFoot(PageSize(alto.width(), alto.height() + alto.width() * HEIGHT / WIDTH), FOOT);
}

double DoverPlace::floorBehind() const {
  return _alto.body().minY() + (_portrait == AltoPortrait::WHOLE ? 720 : 495) * _unit;
}

double DoverPlace::floorBeside() const {
  return _portrait == AltoPortrait::WHOLE ? _alto.body().maxY() : _alto.body().maxY() - 25 * _unit;
}

bool DoverPlace::isUnder() const {
  return _alto.group().maxY() > _alto.body().maxY() + FOOT;
}

double DoverPlace::partOfTheWay(double left, double width) const {
  const double hidden = _alto.body().minX() + _alto.body().width() * shownBy(_hasFurniture) - width;
  const double whole  = _alto.body().maxX() + GAP;
  return std::max(0.0, std::min(1.0, (left - hidden) / (whole - hidden)));
}

PageRect DoverPlace::frameBehind() const {
  const double width  = WIDTH * scaleIn(_portrait) * _unit;
  const double height = HEIGHT * scaleIn(_portrait) * _unit;
  const double left   = _alto.group().maxX() - width;
  const double floor  = floorBehind() + (floorBeside() - floorBehind()) * partOfTheWay(left, width);
  return PageRect(left, floor - height, width, height);
}

PageRect DoverPlace::frame() const {
  if (!isUnder()) {
    return frameBehind();
  }
  const double width  = _alto.body().width();
  const double height = width * HEIGHT / WIDTH;
  return PageRect(_alto.body().minX(), _alto.group().maxY() - height, width, height);
}

PageRect DoverPlace::nameIn(const PageRect& frame) const {
  const double scale  = frame.width() / WIDTH;
  const double height = DrawnDevice::nameHeightFor(_unit > LARGE_FROM || isUnder() ? LARGE_NAME : SMALL_NAME);
  const double middle = frame.minX() + (isUnder() ? 732 : 1575) * scale;
  const double top    = frame.minY() + (isUnder() ? 906 * scale - height / 2 : 440 * scale - height - HALO * 3);
  return PageRect(middle - NAME_WIDTH / 2, top, NAME_WIDTH, height);
}

double DoverPlace::firstShown() const {
  return isUnder() ? _alto.body().minX() : _alto.monitor().midX();
}

DrawnDevice DoverPlace::drawn(const AltoDevice& dover) const {
  const PageRect place = frame();
  const double   left  = std::max(place.minX(), firstShown());
  return DrawnDevice(dover, PageRect(left, place.minY(), place.maxX() - left, place.height()), nameIn(place), true);
}

void DoverPlace::addWire(const PageRect& wire, std::vector<DrawnBox>* boxes) {
  boxes->push_back(DrawnBox(PageRect(wire.minX() - HALO, wire.minY() - HALO, wire.width() + 2 * HALO, wire.height() + 2 * HALO), 0, DrawingColors::WHITE, 0));
  boxes->push_back(DrawnBox(wire, 0, DrawingColors::INK, 0));
}

void DoverPlace::addWireTo(const PageRect& frame, std::vector<DrawnBox>* boxes) const {
  const double inside = 10;
  if (isUnder()) {
    const double from = _alto.body().maxY() - inside;
    addWire(PageRect(_alto.monitor().midX() - WIRE / 2, from, WIRE, frame.minY() + inside - from), boxes);
    return;
  }
  const double from = _alto.base().maxX() - inside;
  const double to   = frame.minX() + 160 * frame.width() / WIDTH;
  if (to > _alto.base().maxX()) {
    const double height = _alto.body().minY() + (_portrait == AltoPortrait::WHOLE ? 700 : 480) * _unit;
    addWire(PageRect(from, height, to - from, WIRE), boxes);
  }
}

std::vector<DrawnBox> DoverPlace::boxes() const {
  const PageRect        place = frame();
  const double          cut   = firstShown();
  std::vector<DrawnBox> boxes;
  addWireTo(place, &boxes);
  for (const DrawnBox& box : DeviceDrawing::of(DeviceKind::DOVER).boxesIn(place)) {
    const double left = std::max(cut, box.rect().minX());
    if (box.rect().maxX() > left) {
      boxes.push_back(DrawnBox(PageRect(left, box.rect().minY(), box.rect().maxX() - left, box.rect().height()), box.corner(), box.color(), box.edge()));
    }
  }
  return boxes;
}
