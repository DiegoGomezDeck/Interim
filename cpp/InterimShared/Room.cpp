#include "Room.hpp"

#include "RestrictedPath.hpp"
#include "SharedConversions.hpp"


const std::string Room::NONE = "";

Room::Room(const std::string& name, const std::string& description, const std::string& help, const std::string& screenshot, bool featured,
           const std::vector<std::string>& topics, const std::string& backportLabel, const std::string& entry, const std::vector<RoomMachine>& machines,
           const std::vector<NamedSnapshot>& snapshots) :
  Room(name, description, help, screenshot, featured, topics, backportLabel, entry, machines, snapshots, SetupValues())
{
}

Room::Room(const std::string& name, const std::string& description, const std::string& help, const std::string& screenshot, bool featured,
           const std::vector<std::string>& topics, const std::string& backportLabel, const std::string& entry, const std::vector<RoomMachine>& machines,
           const std::vector<NamedSnapshot>& snapshots, const SetupValues& setup) :
  _name(name),
  _description(description),
  _help(help),
  _screenshot(screenshotOf(screenshot, machines)),
  _featured(featured),
  _topics(topics),
  _backportLabel(backportLabel),
  _entry(entry),
  _machines(machines),
  _lanes(lanesOf(machines)),
  _snapshots(snapshots),
  _setup(setup)
{
}

Room::Room(const Run& run) :
  _name(run.name()),
  _description(run.description()),
  _help(NONE),
  _screenshot(run.screenshot()),
  _featured(run.featured()),
  _topics(run.topics()),
  _backportLabel(NONE),
  _entry(NONE),
  _machines(oneMachineOn(run)),
  _lanes(lanesOf(_machines)),
  _snapshots(),
  _setup()
{
}

std::vector<RoomMachine> Room::oneMachineOn(const Run& run) {
  std::vector<RoomMachine> machines;
  machines.push_back(RoomMachine(run.name(), run, OFF_THE_ROOM_CABLE));
  return machines;
}

std::string Room::screenshotOf(const std::string& screenshot, const std::vector<RoomMachine>& machines) {
  if (!screenshot.empty()) {
    return screenshot;
  }
  return machines.at(SharedConversions::toIndex(0)).run().screenshot();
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
      lanes[SharedConversions::toIndex(cableLane)] = lanes[SharedConversions::toIndex(cableLane)].with(index);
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

bool Room::hasScreenshotIn(const std::string& folder, const ResourceFiles* files) const {
  return !_screenshot.empty() && RestrictedPath::isIn(folder, _screenshot, files);
}

std::string Room::screenshotIn(const std::string& folder) const {
  return RestrictedPath::in(folder, _screenshot);
}

bool Room::featured() const {
  return _featured;
}

const std::vector<std::string>& Room::topics() const {
  return _topics;
}

bool Room::isAbout(const std::string& topic) const {
  return includes(_topics, topic);
}

const std::string& Room::backportLabel() const {
  return _backportLabel;
}

Room Room::withBackportLabel(const std::string& backportLabel) const {
  return Room(_name, _description, _help, _screenshot, _featured, _topics, backportLabel, _entry, _machines, _snapshots, _setup);
}

const std::string& Room::entry() const {
  return _entry;
}

Room Room::withEntry(const std::string& entry) const {
  return Room(_name, _description, _help, _screenshot, _featured, _topics, _backportLabel, entry, _machines, _snapshots, _setup);
}

int Room::size() const {
  return SharedConversions::toInt(_machines.size());
}

bool Room::hasSound() const {
  for (int index = 0; index < size(); index++) {
    if (machine(index).run().hasSound()) {
      return true;
    }
  }
  return false;
}

const RoomMachine& Room::machine(int index) const {
  return _machines.at(SharedConversions::toIndex(index));
}

const std::vector<RoomLane>& Room::lanes() const {
  return _lanes;
}

const std::vector<NamedSnapshot>& Room::snapshots() const {
  return _snapshots;
}

Room Room::withSnapshots(const std::vector<NamedSnapshot>& snapshots) const {
  return Room(_name, _description, _help, _screenshot, _featured, _topics, _backportLabel, _entry, _machines, snapshots, _setup);
}

const SetupValues& Room::setup() const {
  return _setup;
}

Room Room::withSetup(const SetupValues& setup) const {
  return Room(_name, _description, _help, _screenshot, _featured, _topics, _backportLabel, _entry, _machines, _snapshots, setup);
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

bool Room::includes(const std::vector<std::string>& texts, const std::string& text) {
  for (int index = 0; index < SharedConversions::toInt(texts.size()); index++) {
    if (texts[SharedConversions::toIndex(index)] == text) {
      return true;
    }
  }
  return false;
}

std::vector<NamedSnapshot> Room::snapshotsIn(const std::string& restricted, const ResourceFiles* files) const {
  std::vector<NamedSnapshot> there;
  for (int index = 0; index < SharedConversions::toInt(_snapshots.size()); index++) {
    const NamedSnapshot& snapshot = _snapshots[SharedConversions::toIndex(index)];
    if (RestrictedPath::isIn(restricted, snapshot.file(), files)) {
      there.push_back(snapshot);
    }
  }
  return there;
}

bool Room::isAvailableIn(const std::string& restricted, const ResourceFiles* files) const {
  return missingPacksIn(restricted, files).empty();
}
