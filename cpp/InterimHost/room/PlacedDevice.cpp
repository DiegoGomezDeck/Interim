#include "PlacedDevice.hpp"

#include <algorithm>


PlacedDevice::PlacedDevice(const AltoDevice& device, const PageRect& screen, int place, int devices) :
  _device(device),
  _plug(0, 0),
  _slot(std::min(WIDEST_SLOT, screen.width() / devices))
{
  _plug = PagePoint(screen.midX() + (place - (devices - 1) / 2.0) * _slot, screen.maxY());
}

const AltoDevice& PlacedDevice::device() const {
  return _device;
}

bool PlacedDevice::hasName() const {
  return _slot >= LEAST_SLOT;
}

PageRect PlacedDevice::wire() const {
  return PageRect(_plug.x() - WIRE / 2, _plug.y(), WIRE, LEAD);
}

PageRect PlacedDevice::icon() const {
  return PageRect(_plug.x() - ICON / 2, _plug.y() + LEAD, ICON, ICON);
}

PageRect PlacedDevice::name() const {
  return PageRect(_plug.x() - _slot / 2, icon().maxY() + NAME_GAP, _slot, NAME_HEIGHT);
}

PageRect PlacedDevice::frame() const {
  return PageRect(name().minX(), _plug.y(), _slot, name().maxY() - _plug.y());
}
