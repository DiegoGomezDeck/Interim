#include "DrawnDevice.hpp"

#include "room/DeviceLetters.hpp"

#include <algorithm>


DrawnDevice::DrawnDevice(const AltoDevice& device, const PageRect& frame, const PageRect& name) :
  _device(device),
  _frame(frame),
  _name(name)
{
}

double DrawnDevice::nameHeightFor(double nameSize) {
  return nameSize + NAME_PADDING;
}

DrawnDevice DrawnDevice::namedInside(const AltoDevice& device, const PageRect& frame) {
  const DeviceLetters letters = DeviceLetters::fitting(device.name(), frame.width() / 2, LARGEST_NAME);
  const double        width   = letters.widthOf(device.name());
  return DrawnDevice(device, frame, PageRect(frame.midX() - width / 2, frame.midY() - letters.height() / 2, width, letters.height()));
}

const AltoDevice& DrawnDevice::device() const {
  return _device;
}

const PageRect& DrawnDevice::frame() const {
  return _frame;
}

const PageRect& DrawnDevice::name() const {
  return _name;
}

PageRect DrawnDevice::withItsName() const {
  const double left = std::min(_frame.minX(), _name.minX());
  const double top  = std::min(_frame.minY(), _name.minY());
  return PageRect(left, top, std::max(_frame.maxX(), _name.maxX()) - left, std::max(_frame.maxY(), _name.maxY()) - top);
}

double DrawnDevice::nameSize() const {
  return _name.height() - NAME_PADDING;
}
