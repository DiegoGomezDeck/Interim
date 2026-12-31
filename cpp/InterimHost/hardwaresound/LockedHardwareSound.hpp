#ifndef LockedHardwareSound_hpp
#define LockedHardwareSound_hpp

#include "hardwaresound/LockedHardwareNoises.hpp"
#include "hardwaresound/RoomHardwareSound.hpp"
#include "room/MachineFocus.hpp"

#include <memory>
#include <mutex>
#include <vector>


class LockedHardwareSound : public MachineFocus {
private:
  RoomHardwareSound* const                           _sound;
  std::mutex                                         _mutex;
  std::vector<std::unique_ptr<LockedHardwareNoises>> _noises;

public:
  LockedHardwareSound(int altos, RoomHardwareSound* sound);

  LockedHardwareSound(const LockedHardwareSound&) = delete;

  LockedHardwareSound& operator=(const LockedHardwareSound&) = delete;

  HardwareNoiseSink* noisesOf(int alto) const;

  void focus(int alto) override;

  void switchTo(bool on);

  void switchFansAndMotorsTo(bool on);

  void mixInto(float* levels, int frames);

};


#endif
