#include "DrawnDevice.hpp"

#include "room/DeviceDrawing.hpp"
#include "room/DeviceLetters.hpp"

#include <algorithm>


DrawnDevice::DrawnDevice(const AltoDevice& device, const PageRect& frame, const PageRect& name) :
  DrawnDevice(device, frame, name, PackLabel::none())
{
}

DrawnDevice::DrawnDevice(const AltoDevice& device, const PageRect& frame, const PageRect& name, const PackLabel& pack) :
  _device(device),
  _frame(frame),
  _name(name),
  _pack(pack)
{
}

double DrawnDevice::nameHeightFor(double nameSize) {
  return nameSize + NAME_PADDING;
}

DrawnDevice DrawnDevice::namedInside(const AltoDevice& device, const PageRect& frame) {
  const PageRect      glass   = DeviceDrawing::of(device.kind()).glassIn(frame);
  const PackLabel     pack    = PackLabel::on(PageRect(glass.minX(), glass.minY(), glass.width() / 2 - HALF_MARGIN, glass.height()), device.pack());
  const DeviceLetters letters = DeviceLetters::fitting(device.name(), glass.width() / 2 - HALF_MARGIN, LARGEST_NAME);
  const double        width   = letters.widthOf(device.name());
  const double        middle  = pack.isShown() ? glass.midX() + glass.width() / 4 : frame.midX();
  return DrawnDevice(device, frame, PageRect(middle - width / 2, frame.midY() - letters.height() / 2, width, letters.height()), pack);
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

const PackLabel& DrawnDevice::pack() const {
  return _pack;
}

PageRect DrawnDevice::withItsName() const {
  const double left = std::min(_frame.minX(), _name.minX());
  const double top  = std::min(_frame.minY(), _name.minY());
  return PageRect(left, top, std::max(_frame.maxX(), _name.maxX()) - left, std::max(_frame.maxY(), _name.maxY()) - top);
}

double DrawnDevice::nameSize() const {
  return _name.height() - NAME_PADDING;
}
