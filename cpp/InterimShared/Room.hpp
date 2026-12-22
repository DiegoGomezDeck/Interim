#ifndef Room_hpp
#define Room_hpp

#include "Background.hpp"
#include "RoomLane.hpp"
#include "RoomMachine.hpp"
#include "ResourceFiles.hpp"
#include "PlannedMachine.hpp"
#include "RoomPlan.hpp"
#include "RunCatalogue.hpp"

#include <string>
#include <vector>


class Room {
private:
  static const std::string NONE;
  static const int         NO_CABLE_LANE      = -1;
  static const bool        ON_THE_ROOM_CABLE  = true;
  static const bool        OFF_THE_ROOM_CABLE = false;

  const std::string              _name;
  const std::string              _description;
  const std::string              _help;
  const std::string              _screenshot;
  const std::vector<RoomMachine> _machines;
  const std::vector<RoomLane>    _lanes;

  Room(const std::string& name, const std::string& description, const std::string& help, const std::string& screenshot, const std::vector<RoomMachine>& machines);

  static std::string screenshotOf(const RoomPlan& plan, const std::vector<RoomMachine>& machines);

  static void refuseSharedHostAddresses(const RoomPlan& plan);

  static bool shareAHostAddress(const PlannedMachine& one, const PlannedMachine& other);

  static RoomMachine machineOf(const RoomPlan& plan, int index, const RunCatalogue* catalogue);

  static std::vector<RoomMachine> oneMachineOn(const Run& run);

  static std::vector<RoomLane> lanesOf(const std::vector<RoomMachine>& machines);

  static bool includes(const std::vector<std::string>& packs, const std::string& pack);

public:
  explicit Room(const Run& run);

  static Room of(const RoomPlan& plan, const RunCatalogue* catalogue);

  const std::string& name() const;

  const std::string& description() const;

  const Background& background() const;

  const std::string& help() const;

  const std::string& screenshot() const;

  bool hasScreenshotIn(const std::string& restricted, const ResourceFiles* files) const;

  std::string screenshotIn(const std::string& restricted) const;

  int size() const;

  const RoomMachine& machine(int index) const;

  const std::vector<RoomLane>& lanes() const;

  std::vector<std::string> missingPacksIn(const std::string& restricted, const ResourceFiles* files) const;

  bool isAvailableIn(const std::string& restricted, const ResourceFiles* files) const;

};


#endif
