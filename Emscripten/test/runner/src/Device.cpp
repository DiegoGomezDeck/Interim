#include "Device.hpp"


Device::Device(const std::string& name, int width, int height, double scale, bool mobile) :
  _name(name),
  _width(width),
  _height(height),
  _scale(scale),
  _mobile(mobile)
{
}

Device Device::window(int width, int height) {
  return window(width, height, 1);
}

Device Device::window(int width, int height, double scale) {
  return Device(std::to_string(width) + "x" + std::to_string(height) + " window", width, height, scale, false);
}

const std::string& Device::name() const {
  return _name;
}

int Device::width() const {
  return _width;
}

int Device::height() const {
  return _height;
}

JSON Device::metrics() const {
  return JSON::object({ { "width", _width }, { "height", _height }, { "deviceScaleFactor", _scale }, { "mobile", _mobile }, { "screenWidth", _width }, { "screenHeight", _height } });
}

JSON Device::touch() const {
  return _mobile ? JSON::object({ { "enabled", true }, { "maxTouchPoints", 1 } }) : JSON::object({ { "enabled", false } });
}

JSON Device::viewport() const {
  return JSON::object({ { "width", _width }, { "height", _height } });
}
