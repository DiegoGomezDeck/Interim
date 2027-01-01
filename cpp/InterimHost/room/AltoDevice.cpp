#include "AltoDevice.hpp"


AltoDevice::AltoDevice(DeviceKind kind, const std::string& name) :
  AltoDevice(kind, name, 0)
{
}

AltoDevice::AltoDevice(DeviceKind kind, const std::string& name, int drive) :
  AltoDevice(kind, name, drive, "")
{
}

AltoDevice::AltoDevice(DeviceKind kind, const std::string& name, int drive, const std::string& pack) :
  _kind(kind),
  _name(name),
  _drive(drive),
  _pack(pack)
{
}

DeviceKind AltoDevice::kind() const {
  return _kind;
}

const std::string& AltoDevice::name() const {
  return _name;
}

int AltoDevice::drive() const {
  return _drive;
}

const std::string& AltoDevice::pack() const {
  return _pack;
}

bool AltoDevice::isOfEveryAlto() const {
  return _kind == DeviceKind::FIRST_DIABLO;
}

bool AltoDevice::fitsOnARack() const {
  return _kind != DeviceKind::DOVER && !isOfEveryAlto();
}

bool AltoDevice::operator==(const AltoDevice& other) const {
  return _kind == other._kind && _name == other._name && _drive == other._drive && _pack == other._pack;
}
