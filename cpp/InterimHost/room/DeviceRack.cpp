#include "DeviceRack.hpp"

#include "SharedConversions.hpp"
#include "room/DeviceDrawing.hpp"
#include "room/DrawingColors.hpp"

#include <algorithm>


static const double OUTLINE = 2;

DeviceRack::DeviceRack(const PageRect& monitor, const std::vector<AltoDevice>& devices, const PageRect& page) :
  _monitor(monitor),
  _page(page),
  _devices(devices),
  _unit(monitor.width() / MONITOR_WIDTH),
  _letters(lettersThatFit()),
  _scale(1)
{
  _scale = scaleThatFits();
}

double DeviceRack::ownWidthOf(DeviceKind kind) {
  switch (kind) {
    case DeviceKind::TRIDENT_T300:
      return 84;
    case DeviceKind::LOUDSPEAKER:
      return 86;
    case DeviceKind::AUDIO_DAC:
      return 104;
    default:
      return 150;
  }
}

double DeviceRack::widthOf(const AltoDevice& device) const {
  return std::min(ownWidthOf(device.kind()), isFurniture() ? WIDEST_IN_A_SHELF : WIDTH) * _unit;
}

double DeviceRack::heightOf(const AltoDevice& device) const {
  return DeviceDrawing::of(device.kind()).heightFor(widthOf(device));
}

double DeviceRack::left() const {
  return _monitor.maxX() + LEFT * _unit;
}

double DeviceRack::bottom() const {
  return _monitor.minY() + HEIGHT * _unit;
}

std::string DeviceRack::longestName() const {
  std::string longest = " ";
  for (const AltoDevice& device : _devices) {
    longest = device.name().size() > longest.size() ? device.name() : longest;
  }
  return longest;
}

DeviceLetters DeviceRack::lettersThatFit() const {
  const double lane    = MOST_FOR_NAMES * HEIGHT * _unit / std::max(1, SharedConversions::toInt(_devices.size()));
  const double highest = lane - ABOVE_A_NAME - DrawnDevice::nameHeightFor(0);
  return DeviceLetters(std::min(highest, DeviceLetters::fitting(longestName(), WIDTH * _unit, LARGEST_NAME).size()));
}

double DeviceRack::laneOfAName() const {
  return _letters.height() + ABOVE_A_NAME;
}

double DeviceRack::lane() const {
  return isFurniture() ? GAP * _unit : 0;
}

double DeviceRack::scaleThatFits() const {
  double height = 0;
  for (const AltoDevice& device : _devices) {
    height += heightOf(device);
  }
  const double free = HEIGHT * _unit - lane() - laneOfAName() * SharedConversions::toInt(_devices.size());
  return std::min(1.0, free / height);
}

bool DeviceRack::isFurniture() const {
  return _devices.size() > 1;
}

double DeviceRack::heightOfAll() const {
  double height = lane();
  for (const AltoDevice& device : _devices) {
    height += heightOf(device) * _scale + laneOfAName();
  }
  return height;
}

PageRect DeviceRack::nameUnder(const PageRect& frame, const std::string& name) const {
  const double width = _letters.widthOf(name);
  const double left  = std::max(frame.midX() - width / 2, _monitor.maxX() - EDGE_OF_A_MONITOR * _unit);
  return PageRect(std::min(left, _page.maxX() - width), frame.maxY() + ABOVE_A_NAME, width, _letters.height());
}

DrawnDevice DeviceRack::placedOver(const AltoDevice& device, double floor) const {
  const double width  = widthOf(device) * _scale;
  const double height = heightOf(device) * _scale;
  const PageRect frame(left() + (WIDTH * _unit - width) / 2, floor - height, width, height);
  return DrawnDevice(device, frame, nameUnder(frame, device.name()), PackLabel::on(DeviceDrawing::of(device.kind()).glassIn(frame), device.pack()));
}

std::vector<DrawnDevice> DeviceRack::devices() const {
  std::vector<DrawnDevice> placed;
  double                   floor = bottom() - heightOfAll() + lane();
  for (const AltoDevice& device : _devices) {
    floor += heightOf(device) * _scale;
    placed.push_back(placedOver(device, floor));
    floor += laneOfAName();
  }
  return placed;
}

double DeviceRack::leftOfTheWire() const {
  const std::vector<DrawnDevice> placed = devices();
  return isFurniture() ? left() + WIRE_IN_A_SHELF * _unit : placed.front().frame().minX() + WIRE_IN_A_DEVICE * _unit;
}

double DeviceRack::topOfTheWire() const {
  const double top = bottom() - heightOfAll();
  return std::max(_monitor.minY() + HALO, top - WIRE_ABOVE * _unit);
}

std::vector<PageRect> DeviceRack::placesOfTheWires() const {
  const std::vector<DrawnDevice> placed = devices();
  const double                   from   = _monitor.maxX() - INTO_THE_MONITOR;
  const double                   wire   = leftOfTheWire();
  const double                   top    = topOfTheWire();
  std::vector<PageRect>          places;
  places.push_back(PageRect(from, top, wire + WIRE - from, WIRE));
  places.push_back(PageRect(wire, top, WIRE, placed.back().frame().midY() - top));
  for (const DrawnDevice& device : placed) {
    places.push_back(PageRect(wire, device.frame().midY(), device.frame().midX() - wire, WIRE));
  }
  return places;
}

std::vector<DrawnBox> DeviceRack::wires() const {
  std::vector<DrawnBox> wires;
  if (_devices.empty()) {
    return wires;
  }
  const std::vector<PageRect> places = placesOfTheWires();
  for (const PageRect& wire : places) {
    wires.push_back(DrawnBox(PageRect(wire.minX() - HALO, wire.minY() - HALO, wire.width() + 2 * HALO, wire.height() + 2 * HALO), 0, DrawingColors::WHITE, 0));
  }
  for (const PageRect& wire : places) {
    wires.push_back(DrawnBox(wire, 0, DrawingColors::INK, 0));
  }
  return wires;
}

std::vector<DrawnBox> DeviceRack::boxes(DeviceState state) const {
  std::vector<DrawnBox> boxes;
  if (isFurniture()) {
    boxes.push_back(DrawnBox(PageRect(left(), bottom() - heightOfAll(), WIDTH * _unit, heightOfAll()), 3 * _unit, DrawingColors::SHADE, OUTLINE));
  }
  for (const DrawnBox& wire : wires()) {
    boxes.push_back(wire);
  }
  for (const DrawnDevice& device : devices()) {
    if (isFurniture()) {
      boxes.push_back(DrawnBox(PageRect(left(), device.frame().maxY(), WIDTH * _unit, SHELF * _unit), 0, DrawingColors::INK, 0));
    }
    for (const DrawnBox& box : DeviceDrawing::of(device.device().kind(), state).boxesIn(device.frame())) {
      boxes.push_back(box);
    }
  }
  return boxes;
}
