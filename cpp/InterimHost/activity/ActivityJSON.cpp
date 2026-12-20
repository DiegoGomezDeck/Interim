#include "ActivityJSON.hpp"

#include "activity/TaskTitle.hpp"
#include "cpu/MicrocodeNames.hpp"
#include "cpu/PriorityEncoder.hpp"
#include "words/Octal.hpp"


std::string ActivityJSON::of(const AltoHardwareActivity& activity, bool halted) {
  return "{\"halted\":" + boolean(halted) +
         ",\"cycles\":" + std::to_string(activity.frameCycles()) +
         ",\"tasks\":[" + tasks(activity) + "]" +
         ",\"mpc\":" + text(Octal::text(activity.emulatorMPC())) +
         ",\"pc\":" + text(Octal::text(activity.novaPC())) +
         ",\"pcMoving\":" + boolean(activity.isNovaPCMoving()) +
         ",\"drives\":[" + drive("DP0", activity.lights(DiskUnit::DP0)) + "," + drive("DP1", activity.lights(DiskUnit::DP1)) + "]" +
         ",\"dac\":" + std::to_string(activity.dacSamples()) + "}";
}

std::string ActivityJSON::tasks(const AltoHardwareActivity& activity) {
  std::string json;
  for (int number = 0; number < PriorityEncoder::TASK_COUNT; number++) {
    const Task task = (Task) number;
    if (TaskTitle::isNamed(task) || activity.taskCycles(task) > 0) {
      json += (json.empty() ? "" : ",") + ActivityJSON::task(activity, task);
    }
  }
  return json;
}

std::string ActivityJSON::task(const AltoHardwareActivity& activity, Task task) {
  return "{\"name\":" + text(MicrocodeNames::task(task)) + ",\"title\":" + text(TaskTitle::of(task)) + ",\"cycles\":" + std::to_string(activity.taskCycles(task)) + "}";
}

std::string ActivityJSON::drive(const std::string& name, const DiabloLights& lights) {
  return "{\"name\":" + text(name) +
         ",\"loaded\":" + boolean(lights.isLoaded()) +
         ",\"read\":" + boolean(lights.isReading()) +
         ",\"write\":" + boolean(lights.isWriting()) +
         ",\"seek\":" + boolean(lights.isSeeking()) +
         ",\"cylinder\":" + std::to_string(lights.cylinder()) +
         ",\"head\":" + std::to_string(lights.head()) +
         ",\"sector\":" + std::to_string(lights.sector()) + "}";
}

std::string ActivityJSON::boolean(bool value) {
  return value ? "true" : "false";
}

std::string ActivityJSON::text(const std::string& value) {
  return "\"" + value + "\"";
}
