#ifndef AltoDevice_hpp
#define AltoDevice_hpp

#include "room/DeviceKind.hpp"

#include <string>


class AltoDevice {
private:
  DeviceKind  _kind;
  std::string _name;

public:
  AltoDevice(DeviceKind kind, const std::string& name);

  DeviceKind kind() const;

  const std::string& name() const;

  bool isDrawnWithItsAlto() const;

  bool operator==(const AltoDevice& other) const;

};


#endif
