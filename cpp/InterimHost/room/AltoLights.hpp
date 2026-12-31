#ifndef AltoLights_hpp
#define AltoLights_hpp

#include "activity/AltoHardwareActivity.hpp"
#include "activity/CableActivity.hpp"
#include "room/AltoDevice.hpp"
#include "room/DeviceWork.hpp"


class AltoLights {
public:
  static constexpr int NONE          = -1;
  static constexpr int FIRST_DIABLO  = 0;
  static constexpr int SECOND_DIABLO = 1;
  static constexpr int AUDIO_DAC     = 2;
  static constexpr int LOUDSPEAKER   = 3;
  static constexpr int FIRST_TRIDENT = 4;
  static constexpr int DOVER         = FIRST_TRIDENT + AltoHardwareActivity::TRIDENT_DRIVES;
  static constexpr int HYTYPE        = DOVER + 1;
  static constexpr int TRANSCEIVER   = HYTYPE + 1;
  static constexpr int COUNT         = TRANSCEIVER + 1;

private:
  static const int        SOFT  = 010000;
  static const int        LOUD  = 040000;
  static constexpr double DIM   = 0.6;
  static constexpr double HALF  = 0.8;
  static constexpr double WHOLE = 1;

  DeviceWork _works[COUNT];
  double     _volume;

  static DeviceWork workOf(bool isReading, bool isWriting);

  static double volumeOf(int swing);

public:
  AltoLights();

  static DeviceWork workOf(const CableActivity& cable);

  static AltoLights of(const AltoHardwareActivity& activity);

  static int indexOf(const AltoDevice& device);

  static bool isSound(int light);

  void show(int light, DeviceWork work);

  void showVolume(double volume);

  DeviceWork work(int light) const;

  double volume() const;

  double brightness(int light) const;

  int color(int light) const;

  bool changeTo(int light, DeviceWork work);

  bool changeVolumeTo(double volume);

};


#endif
