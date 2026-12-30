#include "TridentPlace.hpp"

#include "SharedConversions.hpp"
#include "room/DeviceDrawing.hpp"
#include "room/DrawingColors.hpp"

#include <algorithm>


TridentPlace::TridentPlace(const AltoFrames& alto) :
  _alto(alto),
  _right(alto.group().maxX()),
  _unit(alto.monitor().width() / MONITOR_WIDTH)
{
}

PageSize TridentPlace::sizeWithPartOf(const PageSize& alto) {
  return PageSize(alto.width() * (CABINET_WIDTH + SHOWN) / CABINET_WIDTH, alto.height());
}

AltoGroup TridentPlace::beside(const PageSize& alto) {
  return AltoGroup::thatSpreads(sizeWithPartOf(alto), alto.width() * (WIDTH - SHOWN) / CABINET_WIDTH, GAP);
}

PageRect TridentPlace::frame() const {
  const double width  = WIDTH * _unit;
  const double height = DeviceDrawing::of(DeviceKind::TRIDENT_T300).heightFor(width);
  return PageRect(_right - width, _alto.body().maxY() - height, width, height);
}

double TridentPlace::nameWidthOf(const AltoDevice& trident) const {
  return SharedConversions::toInt(trident.name().size()) * NAME_SIZE * WIDTH_OF_A_LETTER + SIDES_OF_A_NAME;
}

DrawnDevice TridentPlace::drawn(const AltoDevice& trident) const {
  const PageRect place = frame();
  const double   left  = std::max(place.minX(), _alto.base().maxX());
  const PageRect shown(left, place.minY(), place.maxX() - left, place.height());
  const double   nameWidth = nameWidthOf(trident);
  if (nameWidth > WIDEST_NAME * _unit) {
    return DrawnDevice::unnamed(trident, shown);
  }
  const double nameHeight = DrawnDevice::nameHeightFor(NAME_SIZE);
  const double nameLeft   = std::min(shown.midX() - nameWidth / 2, _right - nameWidth);
  return DrawnDevice(trident, shown, PageRect(nameLeft, place.maxY() - NAME_ABOVE * _unit - nameHeight / 2, nameWidth, nameHeight));
}

std::vector<DrawnBox> TridentPlace::boxes() const {
  const PageRect        place = frame();
  const double          from  = _alto.base().maxX();
  std::vector<DrawnBox> boxes;
  if (place.minX() > from) {
    const PageRect wire(from, place.maxY() - WIRE_ABOVE * _unit, place.minX() - from, WIRE);
    boxes.push_back(DrawnBox(PageRect(wire.minX(), wire.minY() - HALO, wire.width(), WIRE + 2 * HALO), 0, DrawingColors::WHITE, 0));
    boxes.push_back(DrawnBox(wire, 0, DrawingColors::INK, 0));
  }
  for (const DrawnBox& box : DeviceDrawing::of(DeviceKind::TRIDENT_T300).boxesIn(place)) {
    boxes.push_back(box);
  }
  return boxes;
}
