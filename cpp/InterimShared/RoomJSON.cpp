#include "RoomJSON.hpp"

#include "BackgroundJSON.hpp"
#include "BackportJSON.hpp"
#include "FlagJSON.hpp"
#include "HostAddress.hpp"
#include "JSONFileName.hpp"
#include "NamedSnapshotsJSON.hpp"
#include "RunJSON.hpp"
#include "SetupJSON.hpp"
#include "SharedConversions.hpp"
#include "TopicsJSON.hpp"

#include <stdexcept>


const std::string RoomJSON::NONE             = "";
const std::string RoomJSON::MACHINES         = "machines";
const std::string RoomJSON::ENTRY            = "entry";
const std::string RoomJSON::LABEL            = "label";
const std::string RoomJSON::HOST_ADDRESS     = "hostAddress";
const std::string RoomJSON::DRIVE_0          = "drive0";
const std::string RoomJSON::LIST_OF_MACHINES = "it is a list of machines, each a label and a run";

Room RoomJSON::ofRun(const Run& run, const FlatJSONObject& json) {
  const std::string owner = RunJSON::nameOf(run.file());
  return Room(run).withBackportLabel(BackportJSON::readLabel(owner, json)).withEntry(json.textOr(ENTRY, NONE)).withSnapshots(NamedSnapshotsJSON::read(owner, json)).withSetup(SetupJSON::proposedIn(json));
}

Room RoomJSON::read(const std::string& file, const std::string& json) {
  const FlatJSONObject room = objectOf(file, json);
  if (isARun(room)) {
    return ofRun(RunJSON::read(file, json), room);
  }
  const std::vector<RoomMachine> placed = machines(file, room);
  refuseSharedHostAddresses(file, placed);
  return Room(room.textOr("name", JSONFileName::nameOf(file)),
              room.textOr("description", NONE),
              room.textOr("help", NONE),
              room.textOr("screenshot", NONE),
              FlagJSON::read("the room " + file, room, "featured"),
              TopicsJSON::read("the room " + file, room),
              BackportJSON::readLabel("the room " + file, room),
              room.textOr(ENTRY, NONE),
              placed,
              NamedSnapshotsJSON::read("the room " + file, room)).withSetup(SetupJSON::proposedIn(room));
}

FlatJSONObject RoomJSON::objectOf(const std::string& file, const std::string& json) {
  try {
    return FlatJSONObject(json);
  }
  catch (const std::invalid_argument& notJSON) {
    throw std::invalid_argument("the room " + file + " is not JSON (" + notJSON.what() + ")");
  }
}

bool RoomJSON::isARun(const FlatJSONObject& room) {
  return room.has(DRIVE_0) && !room.has(MACHINES);
}

std::vector<RoomMachine> RoomJSON::machines(const std::string& file, const FlatJSONObject& room) {
  if (hasNoMachine(room)) {
    throw std::invalid_argument("the room " + file + " has no " + MACHINES + ": " + LIST_OF_MACHINES);
  }
  if (!room.isList(MACHINES)) {
    throw std::invalid_argument("the room " + file + " says " + MACHINES + " " + room.said(MACHINES) + ": " + LIST_OF_MACHINES);
  }
  const Background                   background = BackgroundJSON::read("the room " + file, room);
  const std::vector<FlatJSONObject>& listed     = room.list(MACHINES);
  std::vector<RoomMachine>           machines;
  for (int index = 0; index < SharedConversions::toInt(listed.size()); index++) {
    machines.push_back(machine(file, listed[SharedConversions::toIndex(index)], index, background));
  }
  return machines;
}

bool RoomJSON::hasNoMachine(const FlatJSONObject& room) {
  return !room.has(MACHINES) || (room.isList(MACHINES) && room.list(MACHINES).empty());
}

RoomMachine RoomJSON::machine(const std::string& file, const FlatJSONObject& machine, int index, const Background& background) {
  const std::string name = placeOfMachine(file, index);
  if (!machine.hasText(LABEL)) {
    throw std::invalid_argument(name + " has no " + LABEL + ": it is the text the machine shows");
  }
  return RoomMachine(machine.text(LABEL), RunJSON::runOf(name, runFile(file, index), machine).onBackground(background), machine.has(HOST_ADDRESS));
}

std::string RoomJSON::nameOfMachine(const std::string& file, const Room& room, int index) {
  return room.machine(index).run().file() == file ? RunJSON::nameOf(file) : placeOfMachine(file, index);
}

std::string RoomJSON::placeOfMachine(const std::string& file, int index) {
  return "machine " + std::to_string(index + 1) + " of the room " + file;
}

std::string RoomJSON::runFile(const std::string& file, int index) {
  return JSONFileName::fileOf(JSONFileName::nameOf(file) + "-" + std::to_string(index + 1));
}

void RoomJSON::refuseSharedHostAddresses(const std::string& file, const std::vector<RoomMachine>& machines) {
  for (int index = 0; index < SharedConversions::toInt(machines.size()); index++) {
    const RoomMachine& machine = machines[SharedConversions::toIndex(index)];
    for (int earlier = 0; earlier < index; earlier++) {
      if (shareAHostAddress(machines[SharedConversions::toIndex(earlier)], machine)) {
        throw std::invalid_argument(placeOfMachine(file, index) + " says " + HOST_ADDRESS + " \"" + HostAddress::textOf(machine.run().hostAddress()) + "\", which machine " + std::to_string(earlier + 1) + " has: each Alto on the room's cable has a host address of its own");
      }
    }
  }
}

bool RoomJSON::shareAHostAddress(const RoomMachine& one, const RoomMachine& other) {
  return one.isOnTheRoomCable() && other.isOnTheRoomCable() && one.run().hostAddress() == other.run().hostAddress();
}
