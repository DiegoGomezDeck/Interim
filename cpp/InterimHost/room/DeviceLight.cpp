#include "DeviceLight.hpp"


DeviceLight::DeviceLight(int machine, int light, const PageRect& lamp) :
  _machine(machine),
  _light(light),
  _lamp(lamp),
  _waves(SoundWaves::none())
{
}

DeviceLight::DeviceLight(int machine, int light, const PageRect& lamp, const SoundWaves& waves) :
  _machine(machine),
  _light(light),
  _lamp(lamp),
  _waves(waves)
{
}

int DeviceLight::machine() const {
  return _machine;
}

int DeviceLight::light() const {
  return _light;
}

const PageRect& DeviceLight::lamp() const {
  return _lamp;
}

bool DeviceLight::hasWaves() const {
  return _waves.farthest() > 0;
}

const SoundWaves& DeviceLight::waves() const {
  return _waves;
}

bool DeviceLight::operator==(const DeviceLight& other) const {
  return _machine == other._machine && _light == other._light && _lamp == other._lamp && _waves == other._waves;
}
