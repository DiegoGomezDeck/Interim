#include "RoomPlan.hpp"

#include "SharedConversions.hpp"


RoomPlan::RoomPlan(const std::string& file, const std::string& name, const std::string& description, const std::vector<PlannedMachine>& machines) :
  _file(file),
  _name(name),
  _description(description),
  _machines(machines)
{
}

const std::string& RoomPlan::file() const {
  return _file;
}

const std::string& RoomPlan::name() const {
  return _name;
}

const std::string& RoomPlan::description() const {
  return _description;
}

int RoomPlan::size() const {
  return SharedConversions::toInt(_machines.size());
}

const PlannedMachine& RoomPlan::machine(int index) const {
  return _machines.at(SharedConversions::toIndex(index));
}
