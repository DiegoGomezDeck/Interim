#ifndef Room_hpp
#define Room_hpp

#include "RoomMachine.hpp"
#include "ResourceFiles.hpp"
#include "RoomPlan.hpp"
#include "RunCatalogue.hpp"

#include <string>
#include <vector>


class Room {
private:
  const std::string              _name;
  const std::string              _description;
  const std::vector<RoomMachine> _machines;

  Room(const std::string& name, const std::string& description, const std::vector<RoomMachine>& machines);

  static RoomMachine machineOf(const RoomPlan& plan, int index, const RunCatalogue* catalogue);

  static std::vector<RoomMachine> oneMachineOn(const Run& run);

public:
  explicit Room(const Run& run);

  static Room of(const RoomPlan& plan, const RunCatalogue* catalogue);

  const std::string& name() const;

  const std::string& description() const;

  int size() const;

  const RoomMachine& machine(int index) const;

  bool isAvailableIn(const std::string& restricted, const ResourceFiles* files) const;

};


#endif
