#ifndef Device_hpp
#define Device_hpp

#include "JSON.hpp"

#include <string>


class Device {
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
