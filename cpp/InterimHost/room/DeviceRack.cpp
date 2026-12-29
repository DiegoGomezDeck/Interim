#include "DeviceRack.hpp"

#include "SharedConversions.hpp"
#include "room/DeviceDrawing.hpp"
#include "room/DrawingColors.hpp"

#include <algorithm>


static const double OUTLINE    = 2;
static const double WIRE       = 2;
static const double HALO       = 1;
static const double PLUG       = 452;
static const double PLUG_ABOVE = 417;
static const double MONITOR_AT = 80;

DeviceRack::DeviceRack(const PageRect& monitor, const std::vector<AltoDevice>& devices) :
  _monitor(monitor),
  _devices(devices),
  _unit(monitor.width() / MONITOR_WIDTH),
  _nameSize(_unit > LARGE_FROM ? LARGE_NAME : SMALL_NAME),
  _isNamed(false),
  _scale(1)
{
  _isNamed = namesFit() && scaleFor(true) >= LEAST_NAMED_SCALE;
  _scale   = scaleFor(_isNamed);
}

double DeviceRack::widthOf(DeviceKind kind) {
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

double DeviceRack::heightOf(const AltoDevice& device) const {
  return DeviceDrawing::of(device.kind()).heightFor(widthOf(device.kind())) * _unit;
}

double DeviceRack::left() const {
  return _monitor.maxX() + GAP * _unit;
}

double DeviceRack::bottom() const {
  return _monitor.minY() + HEIGHT * _unit;
}

double DeviceRack::laneFor(bool isNamed) const {
  return GAP * _unit + (isNamed ? _nameSize + NAME_LANE : 0);
}

double DeviceRack::scaleFor(bool isNamed) const {
  double height = 0;
  for (const AltoDevice& device : _devices) {
    height += heightOf(device);
  }
  const double free = (HEIGHT - GAP) * _unit - laneFor(isNamed) * SharedConversions::toInt(_devices.size());
  return std::max(0.0, std::min(1.0, free / height));
}

bool DeviceRack::namesFit() const {
  for (const AltoDevice& device : _devices) {
    if (SharedConversions::toInt(device.name().size()) * _nameSize * WIDTH_OF_A_LETTER + SIDES_OF_A_NAME > WIDTH * _unit) {
      return false;
    }
  }
  return true;
}

bool DeviceRack::isFurniture() const {
  return _devices.size() > 1;
}

double DeviceRack::heightOfAll() const {
  double height = GAP * _unit;
  for (const AltoDevice& device : _devices) {
    height += heightOf(device) * _scale + laneFor(_isNamed);
  }
  return height;
}

DrawnDevice DeviceRack::placedOver(const AltoDevice& device, double floor) const {
  const double   ground = _isNamed ? floor - _nameSize - NAME_LANE : floor;
  const double   width  = std::min(widthOf(device.kind()) * _scale, WIDEST_DEVICE) * _unit;
  const double   height = DeviceDrawing::of(device.kind()).heightFor(width);
  const PageRect frame(left() + (WIDTH * _unit - width) / 2, ground - height, width, height);
  if (!_isNamed) {
    return DrawnDevice::unnamed(device, frame);
  }
  const double nameHeight = DrawnDevice::nameHeightFor(_nameSize);
  return DrawnDevice(device, frame, PageRect(left(), ground + (_nameSize + NAME_LANE - nameHeight) / 2, WIDTH * _unit, nameHeight), !isFurniture());
}

std::vector<DrawnDevice> DeviceRack::devices() const {
  std::vector<DrawnDevice> placed;
  double                   floor = bottom() - heightOfAll() + GAP * _unit;
  for (const AltoDevice& device : _devices) {
    floor += heightOf(device) * _scale + laneFor(_isNamed);
    placed.push_back(placedOver(device, floor));
  }
  return placed;
}

void DeviceRack::addWire(const DrawnDevice& device, std::vector<DrawnBox>* boxes) const {
  const double   middle = _monitor.minX() + (PLUG - MONITOR_AT) * _unit;
  const double   top    = device.frame().midY();
  const PageRect wire(middle - WIRE / 2, top, WIRE, _monitor.minY() + PLUG_ABOVE * _unit - top);
  boxes->push_back(DrawnBox(PageRect(wire.minX() - HALO, wire.minY(), WIRE + 2 * HALO, wire.height()), 0, DrawingColors::WHITE, 0));
  boxes->push_back(DrawnBox(wire, 0, DrawingColors::INK, 0));
}

std::vector<DrawnBox> DeviceRack::boxes() const {
  std::vector<DrawnBox> boxes;
  if (isFurniture()) {
    boxes.push_back(DrawnBox(PageRect(left(), bottom() - heightOfAll(), WIDTH * _unit, heightOfAll()), 3 * _unit, DrawingColors::SHADE, OUTLINE));
  }
  for (const DrawnDevice& device : devices()) {
    if (isFurniture()) {
      boxes.push_back(DrawnBox(PageRect(left(), device.frame().maxY(), WIDTH * _unit, SHELF), 0, DrawingColors::INK, 0));
    }
    else {
      addWire(device, &boxes);
    }
    for (const DrawnBox& box : DeviceDrawing::of(device.device().kind()).boxesIn(device.frame())) {
      boxes.push_back(box);
    }
  }
  return boxes;
}
