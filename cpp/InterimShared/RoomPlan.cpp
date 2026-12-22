#include "RoomPlan.hpp"

#include "SharedConversions.hpp"


RoomPlan::RoomPlan(const std::string& file, const std::string& name, const std::string& description, const std::string& screenshot,
                   const std::vector<PlannedMachine>& machines, const Background& background) :
  _file(file),
  _name(name),
  _description(description),
  _screenshot(screenshot),
  _machines(machines),
  _background(background)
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

const std::string& RoomPlan::screenshot() const {
  return _screenshot;
}

int RoomPlan::size() const {
  return SharedConversions::toInt(_machines.size());
}

const PlannedMachine& RoomPlan::machine(int index) const {
  return _machines.at(SharedConversions::toIndex(index));
}

const Background& RoomPlan::background() const {
  return _background;
}
