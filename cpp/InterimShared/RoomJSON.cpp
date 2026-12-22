#include "RoomJSON.hpp"

#include "BackgroundJSON.hpp"
#include "HostAddress.hpp"
#include "JSONFileName.hpp"
#include "RunCommandsJSON.hpp"
#include "SharedConversions.hpp"

#include <stdexcept>


const std::string RoomJSON::NONE             = "";
const std::string RoomJSON::MACHINES         = "machines";
const std::string RoomJSON::RUN              = "run";
const std::string RoomJSON::LABEL            = "label";
const std::string RoomJSON::HOST_ADDRESS     = "hostAddress";
const std::string RoomJSON::HELP             = "help";
const std::string RoomJSON::LIST_OF_MACHINES = "it is a list of machines, each with a run and a label";

RoomPlan RoomJSON::read(const std::string& file, const std::string& json) {
  const FlatJSONObject room = objectOf(file, json);
  return RoomPlan(file,
                  room.textOr("name", JSONFileName::nameOf(file)),
                  room.textOr("description", NONE),
                  room.textOr("help", NONE),
                  room.textOr("screenshot", NONE),
                  machines(file, room),
                  BackgroundJSON::read("the room " + file, room));
}

FlatJSONObject RoomJSON::objectOf(const std::string& file, const std::string& json) {
  try {
    return FlatJSONObject(json);
  }
  catch (const std::invalid_argument& notJSON) {
    throw std::invalid_argument("the room " + file + " is not JSON (" + notJSON.what() + ")");
  }
}

std::vector<PlannedMachine> RoomJSON::machines(const std::string& file, const FlatJSONObject& room) {
  if (hasNoMachine(room)) {
    throw std::invalid_argument("the room " + file + " has no " + MACHINES + ": " + LIST_OF_MACHINES);
  }
  if (!room.isList(MACHINES)) {
    throw std::invalid_argument("the room " + file + " says " + MACHINES + " " + room.said(MACHINES) + ": " + LIST_OF_MACHINES);
  }
  const std::vector<FlatJSONObject>& listed = room.list(MACHINES);
  std::vector<PlannedMachine>        machines;
  for (int index = 0; index < SharedConversions::toInt(listed.size()); index++) {
    machines.push_back(machine(file, listed[SharedConversions::toIndex(index)], index));
  }
  return machines;
}

bool RoomJSON::hasNoMachine(const FlatJSONObject& room) {
  return !room.has(MACHINES) || (room.isList(MACHINES) && room.list(MACHINES).empty());
}

PlannedMachine RoomJSON::machine(const std::string& file, const FlatJSONObject& machine, int index) {
  if (!machine.hasText(RUN) || !machine.hasText(LABEL)) {
    throw std::invalid_argument("the room " + file + " has " + machineOf(index) + " without a run or a label: a machine has both, as strings");
  }
  return withCommands(withHelp(placed(file, machine, index), file, machine, index), file, machine, index);
}

PlannedMachine RoomJSON::placed(const std::string& file, const FlatJSONObject& machine, int index) {
  if (!machine.has(HOST_ADDRESS)) {
    return PlannedMachine(machine.text(RUN), machine.text(LABEL));
  }
  return PlannedMachine(machine.text(RUN), machine.text(LABEL), hostAddress(file, machine, index));
}

PlannedMachine RoomJSON::withHelp(const PlannedMachine& planned, const std::string& file, const FlatJSONObject& machine, int index) {
  if (!machine.has(HELP)) {
    return PlannedMachine(planned);
  }
  if (!isText(machine, HELP)) {
    throw std::invalid_argument("the room " + file + " says " + machineOf(index) + "'s " + HELP + " " + machine.said(HELP) + ": it is a text, as a run's help");
  }
  return planned.withHelp(machine.text(HELP));
}

PlannedMachine RoomJSON::withCommands(const PlannedMachine& planned, const std::string& file, const FlatJSONObject& machine, int index) {
  if (!RunCommandsJSON::areIn(machine)) {
    return PlannedMachine(planned);
  }
  return planned.withCommands(RunCommandsJSON::read("the room " + file, machineOf(index) + "'s ", machine));
}

bool RoomJSON::isText(const FlatJSONObject& object, const std::string& key) {
  return !object.isNull(key) && !object.isBoolean(key) && !object.isList(key);
}

std::string RoomJSON::machineOf(int index) {
  return "machine " + std::to_string(index + 1);
}

int RoomJSON::hostAddress(const std::string& file, const FlatJSONObject& machine, int index) {
  if (!machine.hasText(HOST_ADDRESS) || !HostAddress::isHostAddress(machine.text(HOST_ADDRESS))) {
    throw std::invalid_argument("the room " + file + " says machine " + std::to_string(index + 1) + "'s " + HOST_ADDRESS + " " + HostAddress::complaintAbout(machine.said(HOST_ADDRESS)));
  }
  return HostAddress::of(machine.text(HOST_ADDRESS));
}
