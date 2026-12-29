#include "PlacedDevice.hpp"

#include <algorithm>


PlacedDevice::PlacedDevice(const AltoDevice& device, const PageRect& screen, int place, int devices, bool isBeside) :
  _device(device),
  _plug(0, 0),
  _slot(isBeside ? std::min(SLOT_BESIDE, screen.height() / devices) : std::min(WIDEST_SLOT, screen.width() / devices)),
  _isBeside(isBeside)
{
  const double fromTheMiddle = (place - (devices - 1) / 2.0) * _slot;
  _plug = _isBeside ? PagePoint(screen.maxX(), screen.midY() + fromTheMiddle) : PagePoint(screen.midX() + fromTheMiddle, screen.maxY());
}

const AltoDevice& PlacedDevice::device() const {
  return _device;
}

bool PlacedDevice::hasName() const {
  return !_isBeside && _slot >= LEAST_SLOT;
}

PageRect PlacedDevice::wire() const {
  return _isBeside ? PageRect(_plug.x(), _plug.y() - WIRE / 2, LEAD, WIRE) : PageRect(_plug.x() - WIRE / 2, _plug.y(), WIRE, LEAD);
}

PageRect PlacedDevice::icon() const {
  return _isBeside ? PageRect(_plug.x() + LEAD, _plug.y() - ICON / 2, ICON, ICON) : PageRect(_plug.x() - ICON / 2, _plug.y() + LEAD, ICON, ICON);
}

PageRect PlacedDevice::name() const {
  return PageRect(_plug.x() - _slot / 2, icon().maxY() + NAME_GAP, _slot, NAME_HEIGHT);
}

PageRect PlacedDevice::frame() const {
  if (_isBeside) {
    return PageRect(_plug.x(), icon().minY(), LEAD + ICON, ICON);
  }
  return PageRect(name().minX(), _plug.y(), _slot, name().maxY() - _plug.y());
}
