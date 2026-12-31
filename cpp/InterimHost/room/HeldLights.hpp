#ifndef HeldLights_hpp
#define HeldLights_hpp

#include "activity/AltoHardwareActivity.hpp"
#include "room/AltoLights.hpp"


class HeldLights {
private:
  static const int FLASH_CYCLES = 300000;
  static const int SOUND_CYCLES = 1500000;

  AltoLights _lights;
  int        _cyclesLeft[AltoLights::COUNT];

  static int cyclesHeld(int light);

  bool changes(int light, DeviceWork work, int cycles);

public:
  HeldLights();

  bool ran(const AltoHardwareActivity& activity);

  bool ran(const AltoLights& now, int cycles);

  void turnOff();

  const AltoLights& lights() const;

};


#endif
