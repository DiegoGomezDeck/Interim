#include "DeviceLetters.hpp"

#include "SharedConversions.hpp"
#include "room/DrawnDevice.hpp"

#include <algorithm>


DeviceLetters::DeviceLetters(double size) :
  _size(size)
{
}

DeviceLetters DeviceLetters::fitting(const std::string& name, double width, double largest) {
  const double fitting = (width - SIDES_OF_A_NAME) / (SharedConversions::toInt(name.size()) * WIDTH_OF_A_LETTER);
  return DeviceLetters(std::max(SMALLEST, std::min(largest, fitting)));
}

double DeviceLetters::size() const {
  return _size;
}

double DeviceLetters::widthOf(const std::string& name) const {
  return SharedConversions::toInt(name.size()) * _size * WIDTH_OF_A_LETTER + SIDES_OF_A_NAME;
}

double DeviceLetters::height() const {
  return DrawnDevice::nameHeightFor(_size);
}
