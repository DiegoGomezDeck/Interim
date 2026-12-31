#ifndef CableLight_hpp
#define CableLight_hpp

#include "room/DeviceWork.hpp"

#include <vector>


class CableLight {
private:
  std::vector<DeviceWork> _transceivers;

  bool hasOneAt(DeviceWork work) const;

public:
  explicit CableLight(int machines);

  void show(int machine, DeviceWork transceiver);

  bool isOn() const;

  int color() const;

};


#endif
