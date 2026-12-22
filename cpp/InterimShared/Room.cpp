#include "Room.hpp"

#include "HostAddress.hpp"
#include "JSONFileName.hpp"
#include "RestrictedPath.hpp"
#include "SharedConversions.hpp"

#include <stdexcept>


const std::string Room::NONE = "";

Room::Room(const std::string& name, const std::string& description, const std::string& help, const std::string& screenshot, const std::vector<RoomMachine>& machines) :
  _name(name),
  _description(description),
  _help(help),
  _screenshot(screenshot),
  _machines(machines),
  _lanes(lanesOf(machines))
{
}

Room::Room(const Run& run) :
  _name(run.name()),
  _description(run.description()),
  _help(NONE),
  _screenshot(run.screenshot()),
  _machines(oneMachineOn(run)),
  _lanes(lanesOf(_machines))
{
}

std::vector<RoomMachine> Room::oneMachineOn(const Run& run) {
  std::vector<RoomMachine> machines;
  machines.push_back(RoomMachine(run.name(), run, OFF_THE_ROOM_CABLE));
  return machines;
}

Room Room::of(const RoomPlan& plan, const RunCatalogue* catalogue) {
  refuseSharedHostAddresses(plan);
  std::vector<RoomMachine> machines;
  for (int index = 0; index < plan.size(); index++) {
    machines.push_back(machineOf(plan, index, catalogue));
  }
  return Room(plan.name(), plan.description(), plan.help(), screenshotOf(plan, machines), machines);
}

std::string Room::screenshotOf(const RoomPlan& plan, const std::vector<RoomMachine>& machines) {
  if (!plan.screenshot().empty()) {
    return plan.screenshot();
  }
  return machines.at(SharedConversions::toIndex(0)).run().screenshot();
}

void Room::refuseSharedHostAddresses(const RoomPlan& plan) {
  for (int index = 0; index < plan.size(); index++) {
    for (int earlier = 0; earlier < index; earlier++) {
      if (shareAHostAddress(plan.machine(earlier), plan.machine(index))) {
        throw std::invalid_argument("the room " + plan.file() + " says machine " + std::to_string(index + 1) + "'s hostAddress \"" + HostAddress::textOf(plan.machine(index).hostAddress()) + "\", which machine " + std::to_string(earlier + 1) + " has: each Alto on the room's cable has a host address of its own");
      }
    }
  }
}

bool Room::shareAHostAddress(const PlannedMachine& one, const PlannedMachine& other) {
  return one.hasHostAddress() && other.hasHostAddress() && one.hostAddress() == other.hostAddress();
}

RoomMachine Room::machineOf(const RoomPlan& plan, int index, const RunCatalogue* catalogue) {
  const PlannedMachine& planned = plan.machine(index);
  const std::string     file    = JSONFileName::fileOf(planned.run());
  if (!catalogue->hasFile(file)) {
    throw std::invalid_argument("the room " + plan.file() + " says machine " + std::to_string(index + 1) + "'s run \"" + planned.run() + "\": it names a run, and there is no run " + file);
  }
  return RoomMachine(planned.label(), planned.runAsPlanned(catalogue->runOfFile(file)).onBackground(plan.background()), planned.hasHostAddress());
}

std::vector<RoomLane> Room::lanesOf(const std::vector<RoomMachine>& machines) {
  std::vector<RoomLane> lanes;
  int                   cableLane = NO_CABLE_LANE;
  for (int index = 0; index < SharedConversions::toInt(machines.size()); index++) {
    if (!machines[SharedConversions::toIndex(index)].isOnTheRoomCable()) {
      lanes.push_back(RoomLane(index, OFF_THE_ROOM_CABLE));
    }
    else if (cableLane == NO_CABLE_LANE) {
      cableLane = SharedConversions::toInt(lanes.size());
      lanes.push_back(RoomLane(index, ON_THE_ROOM_CABLE));
    }
    else {
      lanes[SharedConversions::toIndex(cableLane)].add(index);
    }
  }
  return lanes;
}

const std::string& Room::name() const {
  return _name;
}

const std::string& Room::description() const {
  return _description;
}

const Background& Room::background() const {
  return machine(0).run().background();
}

const std::string& Room::help() const {
  return _help;
}

const std::string& Room::screenshot() const {
  return _screenshot;
}

bool Room::hasScreenshotIn(const std::string& restricted, const ResourceFiles* files) const {
  return !_screenshot.empty() && RestrictedPath::isIn(restricted, _screenshot, files);
}

std::string Room::screenshotIn(const std::string& restricted) const {
  return RestrictedPath::in(restricted, _screenshot);
}

int Room::size() const {
  return SharedConversions::toInt(_machines.size());
}

const RoomMachine& Room::machine(int index) const {
  return _machines.at(SharedConversions::toIndex(index));
}

const std::vector<RoomLane>& Room::lanes() const {
  return _lanes;
}

std::vector<std::string> Room::missingPacksIn(const std::string& restricted, const ResourceFiles* files) const {
  std::vector<std::string> missing;
  for (int index = 0; index < size(); index++) {
    const std::vector<std::string> packs = machine(index).run().missingPacksIn(restricted, files);
    for (int pack = 0; pack < SharedConversions::toInt(packs.size()); pack++) {
      if (!includes(missing, packs[SharedConversions::toIndex(pack)])) {
        missing.push_back(packs[SharedConversions::toIndex(pack)]);
      }
    }
  }
  return missing;
}

bool Room::includes(const std::vector<std::string>& packs, const std::string& pack) {
  for (int index = 0; index < SharedConversions::toInt(packs.size()); index++) {
    if (packs[SharedConversions::toIndex(index)] == pack) {
      return true;
    }
  }
  return false;
}

bool Room::isAvailableIn(const std::string& restricted, const ResourceFiles* files) const {
  return missingPacksIn(restricted, files).empty();
}
