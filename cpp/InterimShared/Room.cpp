#include "Room.hpp"

#include "JSONFileName.hpp"
#include "SharedConversions.hpp"

#include <stdexcept>


Room::Room(const std::string& name, const std::string& description, const std::vector<RoomMachine>& machines) :
  _name(name),
  _description(description),
  _machines(machines)
{
}

Room::Room(const Run& run) :
  _name(run.name()),
  _description(run.description()),
  _machines(oneMachineOn(run))
{
}

std::vector<RoomMachine> Room::oneMachineOn(const Run& run) {
  std::vector<RoomMachine> machines;
  machines.push_back(RoomMachine(run.name(), run));
  return machines;
}

Room Room::of(const RoomPlan& plan, const RunCatalogue* catalogue) {
  std::vector<RoomMachine> machines;
  for (int index = 0; index < plan.size(); index++) {
    machines.push_back(machineOf(plan, index, catalogue));
  }
  return Room(plan.name(), plan.description(), machines);
}

RoomMachine Room::machineOf(const RoomPlan& plan, int index, const RunCatalogue* catalogue) {
  const PlannedMachine& planned = plan.machine(index);
  const std::string     file    = JSONFileName::fileOf(planned.run());
  if (!catalogue->hasFile(file)) {
    throw std::invalid_argument("the room " + plan.file() + " says machine " + std::to_string(index + 1) + "'s run \"" + planned.run() + "\": it names a run, and there is no run " + file);
  }
  return RoomMachine(planned.label(), planned.runAsPlanned(catalogue->runOfFile(file)));
}

const std::string& Room::name() const {
  return _name;
}

const std::string& Room::description() const {
  return _description;
}

int Room::size() const {
  return SharedConversions::toInt(_machines.size());
}

const RoomMachine& Room::machine(int index) const {
  return _machines.at(SharedConversions::toIndex(index));
}

bool Room::isAvailableIn(const std::string& restricted, const ResourceFiles* files) const {
  for (int index = 0; index < size(); index++) {
    if (!machine(index).run().isAvailableIn(restricted, files)) {
      return false;
    }
  }
  return true;
}
