#ifndef Device_hpp
#define Device_hpp

#include "JSON.hpp"

#include <string>
#include <vector>


class Device {
public:
  static const Device              IPHONE_15_PORTRAIT;
  static const std::vector<Device> PHONES;
  static const Device              DESKTOP_WINDOW;
  static const int                 TAP_TARGET_PIXELS = 44;

private:
  std::string _name;
  int         _width;
  int         _height;
  double      _scale;
  bool        _mobile;

public:
  Device(const std::string& name, int width, int height, double scale, bool mobile);

  static Device window(int width, int height);

  static Device window(int width, int height, double scale);

  const std::string& name() const;

  int width() const;

  int height() const;

  JSON metrics() const;

  JSON touch() const;

  JSON viewport() const;

};


#endif
