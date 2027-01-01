#ifndef RoomWiring_hpp
#define RoomWiring_hpp

#include "Room.hpp"
#include "Run.hpp"
#include "room/AltoDevice.hpp"
#include "room/RowLanes.hpp"

#include <vector>


class RoomWiring {
private:
  static constexpr double CABLE_LANE          = 34;
  static constexpr double DEVICES_LANE        = 70;
  static constexpr double DEVICES_BESIDE_LANE = 52;

  std::vector<bool>                    _onTheCable;
  std::vector<std::vector<AltoDevice>> _devices;
  bool                                 _isBeside;
  bool                                 _isDrawn;

  RoomWiring(const std::vector<bool>& onTheCable, const std::vector<std::vector<AltoDevice>>& devices, bool isBeside, bool isDrawn);

public:
  static RoomWiring none();

  static RoomWiring of(const Room& room);

  static RoomWiring of(const Room& room, const std::vector<Run>& runs);

  RoomWiring withDevicesBeside() const;

  RoomWiring withDrawnDevices() const;

  bool hasDrawnDevices() const;

  bool hasDevicesBeside() const;

  int machines() const;

  bool isEmpty() const;

  bool hasCable() const;

  bool hasDevices() const;

  bool isOnTheCable(int machine) const;

  const std::vector<AltoDevice>& devicesOf(int machine) const;

  bool hasFirstPack(int machine) const;

  AltoDevice firstDriveOf(int machine) const;

  bool hasDover(int machine) const;

  bool countsSheetsOn(const AltoDevice& device, int machine) const;

  RowLanes lanes() const;

};


#endif
