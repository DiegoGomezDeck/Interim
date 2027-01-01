#include "DoverPlace.hpp"

#include "room/DeviceDrawing.hpp"
#include "room/DrawingColors.hpp"

#include <algorithm>


DoverPlace::DoverPlace(const AltoFrames& alto, AltoPortrait portrait) :
  _alto(alto),
  _portrait(portrait),
  _unit(alto.monitor().width() / MONITOR_WIDTH)
{
}

double DoverPlace::scaleIn(AltoPortrait portrait) {
  return portrait == AltoPortrait::WHOLE ? 0.5 : 0.4;
}

AltoGroup DoverPlace::behind(const PageSize& alto, const PageSize& withDevices, AltoPortrait portrait) {
  const double dover = alto.width() * WIDTH * scaleIn(portrait) / BODY_WIDTH;
  const double shown = alto.width() * SHOWN;
  return AltoGroup::withLeft(SpreadingWidth::from(shown, dover - shown, GAP), withDevices);
}

AltoGroup DoverPlace::under(const PageSize& alto, const PageSize& withDevices) {
  return AltoGroup::withFoot(PageSize(withDevices.width(), alto.height() + alto.width() * HEIGHT / WIDTH), FOOT);
}

double DoverPlace::floorBehind() const {
  return _alto.body().minY() + (_portrait == AltoPortrait::WHOLE ? 808 : 570) * _unit;
}

double DoverPlace::floorBeside() const {
  return _portrait == AltoPortrait::WHOLE ? _alto.body().maxY() : _alto.body().maxY() - 25 * _unit;
}

bool DoverPlace::isUnder() const {
  return _alto.group().maxY() > _alto.body().maxY() + FOOT;
}

double DoverPlace::partOfTheWay(double right, double width) const {
  const double hidden = _alto.body().minX() - _alto.body().width() * SHOWN + width;
  const double whole  = _alto.body().minX() - GAP;
  return std::max(0.0, std::min(1.0, (hidden - right) / (hidden - whole)));
}

PageRect DoverPlace::frameBehind() const {
  const double width  = WIDTH * scaleIn(_portrait) * _unit;
  const double height = HEIGHT * scaleIn(_portrait) * _unit;
  const double left   = _alto.group().minX();
  const double floor  = floorBehind() + (floorBeside() - floorBehind()) * partOfTheWay(left + width, width);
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

PageRect DoverPlace::besideTheAlto() const {
  const PageRect place = frame();
  const double   end   = isUnder() ? place.maxX() : std::min(place.maxX(), _alto.body().minX());
  return PageRect(place.minX(), place.minY(), end - place.minX(), place.height());
}

PageRect DoverPlace::nameIn(const PageRect& frame) const {
  const double scale  = frame.width() / WIDTH;
  const double height = DrawnDevice::nameHeightFor(_unit > LARGE_FROM || isUnder() ? LARGE_NAME : SMALL_NAME);
  const double shown  = isUnder() ? frame.width() : std::min(frame.maxX(), _alto.body().minX()) - frame.minX();
  const double middle = std::min(shown / 2, MIDDLE_OF_THE_FOOT * scale);
  const double top    = middle > START_OF_THE_FOOT * scale + NAME_WIDTH / 2 ? MIDDLE_HEIGHT_OF_THE_FOOT * scale - height / 2 : 600 * scale + HALO * 3;
  return PageRect(frame.minX() + std::max(0.0, middle - NAME_WIDTH / 2), frame.minY() + top, NAME_WIDTH, height);
}

double DoverPlace::lastShown() const {
  return isUnder() ? _alto.body().maxX() : _alto.monitor().midX();
}

DrawnDevice DoverPlace::drawn(const AltoDevice& dover) const {
  const PageRect place = frame();
  return DrawnDevice(dover, PageRect(place.minX(), place.minY(), std::min(place.maxX(), lastShown()) - place.minX(), place.height()), nameIn(place));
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
  const double from = frame.maxX() - 160 * frame.width() / WIDTH;
  const double to   = _alto.base().minX() + inside;
  if (from < _alto.base().minX()) {
    const double height = _alto.body().minY() + (_portrait == AltoPortrait::WHOLE ? 788 : 555) * _unit;
    addWire(PageRect(from, height, to - from, WIRE), boxes);
  }
}

std::vector<DrawnBox> DoverPlace::boxes(DeviceState state) const {
  const PageRect        place = frame();
  const double          cut   = lastShown();
  std::vector<DrawnBox> boxes;
  addWireTo(place, &boxes);
  for (const DrawnBox& box : DeviceDrawing::of(DeviceKind::DOVER, state).boxesIn(place)) {
    const double right = std::min(cut, box.rect().maxX());
    if (right > box.rect().minX()) {
      boxes.push_back(DrawnBox(PageRect(box.rect().minX(), box.rect().minY(), right - box.rect().minX(), box.rect().height()), box.corner(), box.color(), box.edge()));
    }
  }
  return boxes;
}
