#ifndef Room_hpp
#define Room_hpp

#include "Background.hpp"
#include "NamedSnapshot.hpp"
#include "RoomLane.hpp"
#include "RoomMachine.hpp"
#include "ResourceFiles.hpp"
#include "SetupValues.hpp"

#include <string>
#include <vector>


class Room {
private:
  static const std::string NONE;
  static const int         NO_CABLE_LANE      = -1;
  static const bool        ON_THE_ROOM_CABLE  = true;
  static const bool        OFF_THE_ROOM_CABLE = false;

  const std::string                _name;
  const std::string                _description;
  const std::string                _help;
  const std::string                _screenshot;
  const bool                       _featured;
  const std::vector<std::string>   _topics;
  const std::string                _backportLabel;
  const std::string                _entry;
  const std::vector<RoomMachine>   _machines;
  const std::vector<RoomLane>      _lanes;
  const std::vector<NamedSnapshot> _snapshots;
  const SetupValues                _setup;

  Room(const std::string& name, const std::string& description, const std::string& help, const std::string& screenshot, bool featured,
       const std::vector<std::string>& topics, const std::string& backportLabel, const std::string& entry, const std::vector<RoomMachine>& machines,
       const std::vector<NamedSnapshot>& snapshots, const SetupValues& setup);

  static std::string screenshotOf(const std::string& screenshot, const std::vector<RoomMachine>& machines);

  static std::vector<RoomMachine> oneMachineOn(const Run& run);

  static std::vector<RoomLane> lanesOf(const std::vector<RoomMachine>& machines);

  static bool includes(const std::vector<std::string>& texts, const std::string& text);

public:
  Room(const std::string& name, const std::string& description, const std::string& help, const std::string& screenshot, bool featured,
       const std::vector<std::string>& topics, const std::string& backportLabel, const std::string& entry, const std::vector<RoomMachine>& machines,
       const std::vector<NamedSnapshot>& snapshots);

  explicit Room(const Run& run);

  const std::string& name() const;

  const std::string& description() const;

  const Background& background() const;

  const std::string& help() const;

  const std::string& screenshot() const;

  bool hasScreenshotIn(const std::string& folder, const ResourceFiles* files) const;

  std::string screenshotIn(const std::string& folder) const;

  bool featured() const;

  const std::vector<std::string>& topics() const;

  bool isAbout(const std::string& topic) const;

  const std::string& backportLabel() const;

  Room withBackportLabel(const std::string& backportLabel) const;

  const std::string& entry() const;

  Room withEntry(const std::string& entry) const;

  int size() const;

  bool hasSound() const;

  const RoomMachine& machine(int index) const;

  const std::vector<RoomLane>& lanes() const;

  const std::vector<NamedSnapshot>& snapshots() const;

  Room withSnapshots(const std::vector<NamedSnapshot>& snapshots) const;

  const SetupValues& setup() const;

  Room withSetup(const SetupValues& setup) const;

  std::vector<std::string> missingPacksIn(const std::string& restricted, const ResourceFiles* files) const;

  std::vector<NamedSnapshot> snapshotsIn(const std::string& restricted, const ResourceFiles* files) const;

  bool isAvailableIn(const std::string& restricted, const ResourceFiles* files) const;

};


#endif
