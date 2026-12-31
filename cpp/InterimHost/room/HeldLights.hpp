#ifndef HeldLights_hpp
#define HeldLights_hpp

#include "activity/AltoHardwareActivity.hpp"
#include "room/AltoLights.hpp"


class HeldLights {
private:
  static const int FLASH_CYCLES = 900000;
  static const int SOUND_CYCLES = 1500000;
  static const int SHEET_CYCLES = 6500000;

  AltoLights _lights;
  int        _cyclesLeft[AltoLights::COUNT];
  bool       _hasPrinted;
  bool       _hasTyped;
  DeviceWork _cable;

  static int cyclesHeld(int light, DeviceWork work);

  bool stays(int light, DeviceWork work) const;

  static DeviceWork workOf(bool hasWritten);

  bool changes(int light, DeviceWork work, int cycles);

public:
  HeldLights();

  void printed();

  void typed();

  void communicated(const CableActivity& cable);

  bool ran(const AltoHardwareActivity& activity);

  bool ran(const AltoLights& now, int cycles);

  void turnOff();

  const AltoLights& lights() const;

};


#endif
