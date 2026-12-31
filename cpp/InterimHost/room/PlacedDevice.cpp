#include "PlacedDevice.hpp"

#include "room/DeviceLetters.hpp"

#include <algorithm>


PlacedDevice::PlacedDevice(const AltoDevice& device, const AltoFrames& alto, int place, int devices, bool isBeside) :
  _device(device),
  _plug(0, 0),
  _lead(LEAD + (isBeside ? alto.body().maxX() - alto.side().maxX() : 0)),
  _slot(isBeside ? std::min(SLOT_BESIDE, alto.side().height() / devices) : std::min(WIDEST_SLOT, alto.base().width() / devices)),
  _isBeside(isBeside)
{
  const double fromTheMiddle = (place - (devices - 1) / 2.0) * _slot;
  _plug = _isBeside ? PagePoint(alto.side().maxX(), alto.side().midY() + fromTheMiddle) : PagePoint(alto.base().midX() + fromTheMiddle, alto.base().maxY());
}

const AltoDevice& PlacedDevice::device() const {
  return _device;
}

bool PlacedDevice::hasName() const {
  return !_isBeside && _slot >= LEAST_SLOT;
}

PageRect PlacedDevice::wire() const {
  return _isBeside ? PageRect(_plug.x(), _plug.y() - WIRE / 2, _lead, WIRE) : PageRect(_plug.x() - WIRE / 2, _plug.y(), WIRE, _lead);
}

PageRect PlacedDevice::icon() const {
  return _isBeside ? PageRect(_plug.x() + _lead, _plug.y() - ICON / 2, ICON, ICON) : PageRect(_plug.x() - ICON / 2, _plug.y() + _lead, ICON, ICON);
}

PageRect PlacedDevice::name() const {
  return PageRect(_plug.x() - _slot / 2, icon().maxY() + NAME_GAP, _slot, NAME_HEIGHT);
}

PageRect PlacedDevice::lamp() const {
  return PageRect(icon().maxX() - LAMP / 2, icon().minY() - LAMP / 2, LAMP, LAMP);
}

PageRect PlacedDevice::plate() const {
  const double width = DeviceLetters(NAME_SIZE).widthOf(_device.name());
  return PageRect(name().midX() - width / 2, name().minY(), width, name().height());
}

PageRect PlacedDevice::frame() const {
  if (_isBeside) {
    return PageRect(_plug.x(), icon().minY(), _lead + ICON, ICON);
  }
  return PageRect(name().minX(), _plug.y(), _slot, name().maxY() - _plug.y());
}
