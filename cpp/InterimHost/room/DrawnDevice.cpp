#include "DrawnDevice.hpp"


DrawnDevice::DrawnDevice(const AltoDevice& device, const PageRect& frame, const PageRect& name, bool hasNamePlate) :
  _device(device),
  _frame(frame),
  _name(name),
  _hasNamePlate(hasNamePlate)
{
}

double DrawnDevice::nameHeightFor(double nameSize) {
  return nameSize + NAME_PADDING;
}

DrawnDevice DrawnDevice::unnamed(const AltoDevice& device, const PageRect& frame) {
  return DrawnDevice(device, frame, PageRect(frame.minX(), frame.maxY(), frame.width(), 0), false);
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

bool DrawnDevice::hasNamePlate() const {
  return _hasNamePlate;
}
