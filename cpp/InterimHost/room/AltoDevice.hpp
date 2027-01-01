#ifndef AltoDevice_hpp
#define AltoDevice_hpp

#include "room/DeviceKind.hpp"

#include <string>


class AltoDevice {
private:
  DeviceKind  _kind;
  std::string _name;
  int         _drive;

public:
  AltoDevice(DeviceKind kind, const std::string& name);

  AltoDevice(DeviceKind kind, const std::string& name, int drive);

  DeviceKind kind() const;

  const std::string& name() const;

  int drive() const;

  bool isOfEveryAlto() const;

  bool fitsOnARack() const;

  bool operator==(const AltoDevice& other) const;

};


#endif
