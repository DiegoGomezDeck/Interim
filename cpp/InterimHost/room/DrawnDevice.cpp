#include "DrawnDevice.hpp"

#include "room/DeviceLetters.hpp"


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

bool DrawnDevice::hasName() const {
  return _name.height() > 0;
}

const PageRect& DrawnDevice::name() const {
  return _name;
}

double DrawnDevice::nameSize() const {
  return _name.height() - NAME_PADDING;
}
