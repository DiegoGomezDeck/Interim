#ifndef RoomWiring_hpp
#define RoomWiring_hpp

#include "Room.hpp"
#include "room/AltoDevice.hpp"
#include "room/RowLanes.hpp"

#include <vector>


class RoomWiring {
private:
  static constexpr double CABLE_LANE   = 34;
  static constexpr double DEVICES_LANE = 70;

  std::vector<bool>                    _onTheCable;
  std::vector<std::vector<AltoDevice>> _devices;

  RoomWiring();

public:
  static RoomWiring none();

  static RoomWiring of(const Room& room);

  int machines() const;

  bool isEmpty() const;

  bool hasCable() const;

  bool hasDevices() const;

  bool isOnTheCable(int machine) const;

  const std::vector<AltoDevice>& devicesOf(int machine) const;

  RowLanes lanes() const;

};


#endif
