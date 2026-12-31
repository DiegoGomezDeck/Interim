#ifndef DeviceLight_hpp
#define DeviceLight_hpp

#include "panels/PageRect.hpp"
#include "room/SoundWaves.hpp"


class DeviceLight {
private:
  int        _machine;
  int        _light;
  PageRect   _lamp;
  SoundWaves _waves;

public:
  DeviceLight(int machine, int light, const PageRect& lamp);

  DeviceLight(int machine, int light, const PageRect& lamp, const SoundWaves& waves);

  int machine() const;

  int light() const;

  const PageRect& lamp() const;

  bool hasWaves() const;

  const SoundWaves& waves() const;

  bool operator==(const DeviceLight& other) const;

};


#endif
