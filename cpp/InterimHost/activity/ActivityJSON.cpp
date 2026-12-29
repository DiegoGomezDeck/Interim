#include "ActivityJSON.hpp"

#include "activity/GroupedDigits.hpp"
#include "activity/HeadsPlace.hpp"
#include "activity/TaskGroup.hpp"
#include "activity/TaskTitle.hpp"
#include "cpu/PriorityEncoder.hpp"
#include "microcode/Tasks.hpp"
#include "words/Octal.hpp"


std::string ActivityJSON::of(const AltoHardwareActivity& activity, bool halted) {
  return "{\"halted\":" + booleanOf(halted) +
         ",\"groups\":[" + groups(activity) + "]" +
         ",\"tasks\":[" + tasks(activity) + "]" +
         ",\"mpc\":" + text(Octal::text(activity.emulatorMPC())) +
         ",\"pc\":" + text(Octal::text(activity.novaPC())) +
         ",\"pcMoving\":" + booleanOf(activity.isNovaPCMoving()) +
         ",\"drives\":[" + drive("DP0", activity.lights(DiskUnit::DP0)) + "," + drive("DP1", activity.lights(DiskUnit::DP1)) + "]" +
         ",\"tridents\":[" + tridents(activity) + "]" +
         ",\"dac\":" + text(GroupedDigits::of(activity.dacSamples())) + "}";
}

std::string ActivityJSON::groups(const AltoHardwareActivity& activity) {
  std::string json;
  for (const std::string& group : TaskGroup::all()) {
    json += (json.empty() ? "" : ",") + ("{\"name\":" + text(group) + ",\"percent\":" + std::to_string(activity.groupPercent(group)) + ",\"cycles\":" + text(GroupedDigits::of(activity.groupCycles(group))) + "}");
  }
  return json;
}

std::string ActivityJSON::tasks(const AltoHardwareActivity& activity) {
  std::string json;
  for (int number = 0; number < Tasks::COUNT; number++) {
    const Task task = (Task) number;
    if (activity.isShown(task)) {
      json += (json.empty() ? "" : ",") + ActivityJSON::task(activity, task);
    }
  }
  return json;
}

std::string ActivityJSON::task(const AltoHardwareActivity& activity, Task task) {
  return "{\"name\":" + text(TaskTitle::nameOf(task)) + ",\"title\":" + text(TaskTitle::of(task)) + ",\"group\":" + text(TaskGroup::of(task)) + ",\"cycles\":" + text(GroupedDigits::of(activity.taskCycles(task))) + "}";
}

std::string ActivityJSON::drive(const std::string& name, const DiabloLights& lights) {
  return "{\"name\":" + text(name) +
         ",\"read\":" + booleanOf(lights.isReading()) +
         ",\"write\":" + booleanOf(lights.isWriting()) +
         ",\"seek\":" + booleanOf(lights.isSeeking()) +
         ",\"place\":[" + place(lights) + "]}";
}

std::string ActivityJSON::place(const DiabloLights& lights) {
  std::string json;
  for (const std::string& part : HeadsPlace::of(lights)) {
    json += (json.empty() ? "" : ",") + text(part);
  }
  return json;
}

std::string ActivityJSON::tridents(const AltoHardwareActivity& activity) {
  std::string json;
  for (int drive = 0; drive < AltoHardwareActivity::TRIDENT_DRIVES; drive++) {
    if (activity.tridentLights(drive).isLoaded()) {
      json += (json.empty() ? "" : ",") + trident(drive, activity.tridentLights(drive));
    }
  }
  return json;
}

std::string ActivityJSON::trident(int drive, const TridentLights& lights) {
  return "{\"name\":" + text("Trident " + std::to_string(drive)) +
         ",\"read\":" + booleanOf(lights.isReading()) +
         ",\"write\":" + booleanOf(lights.isWriting()) + "}";
}

std::string ActivityJSON::booleanOf(bool value) {
  return value ? "true" : "false";
}

std::string ActivityJSON::text(const std::string& value) {
  return "\"" + value + "\"";
}
