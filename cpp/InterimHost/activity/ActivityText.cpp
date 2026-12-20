#include "ActivityText.hpp"

#include "activity/DiskActivity.hpp"
#include "activity/TaskTitle.hpp"
#include "cpu/MicrocodeNames.hpp"
#include "cpu/PriorityEncoder.hpp"
#include "disk/DiskUnit.hpp"
#include "words/Octal.hpp"


static const std::string SEPARATOR = " · ";
static const int         GROUP     = 3;

std::vector<InfoLine> ActivityText::of(const AltoHardwareActivity& activity, bool halted) {
  std::vector<InfoLine> lines = {
    plain(InfoStyle::HEADING, "Hardware activity, per frame"),
    plain(InfoStyle::DETAILS, "Emulator aid: a real Alto has no such lamps"),
    plain(InfoStyle::TEXT, halted ? "Halted" : "Running")
  };
  addTasks(&lines, activity);
  lines.push_back(plain(InfoStyle::TEXT, pcs(activity)));
  lines.push_back(plain(InfoStyle::TEXT, drive("DP0", activity.lights(DiskUnit::DP0))));
  lines.push_back(plain(InfoStyle::TEXT, drive("DP1", activity.lights(DiskUnit::DP1))));
  lines.push_back(plain(InfoStyle::TEXT, "DAC " + grouped(activity.dacSamples()) + " samples/frame"));
  return lines;
}

void ActivityText::addTasks(std::vector<InfoLine>* lines, const AltoHardwareActivity& activity) {
  const std::vector<std::string> shown = tasks(activity);
  for (size_t first = 0; first < shown.size(); first += TASKS_PER_LINE) {
    std::string line;
    for (size_t index = first; index < shown.size() && index < first + TASKS_PER_LINE; index++) {
      line += (line.empty() ? "" : SEPARATOR) + shown[index];
    }
    lines->push_back(plain(InfoStyle::TEXT, line));
  }
}

std::string ActivityText::pcs(const AltoHardwareActivity& activity) {
  return "Emulator MPC " + Octal::text(activity.emulatorMPC()) + SEPARATOR + "Nova PC " + Octal::text(activity.novaPC()) + light(" moving", activity.isNovaPCMoving());
}

std::vector<std::string> ActivityText::tasks(const AltoHardwareActivity& activity) {
  std::vector<std::string> shown;
  for (int number = 0; number < PriorityEncoder::TASK_COUNT; number++) {
    const Task task = (Task) number;
    if (TaskTitle::isNamed(task) || activity.taskCycles(task) > 0) {
      shown.push_back(name(task) + " " + grouped(activity.taskCycles(task)));
    }
  }
  return shown;
}

std::string ActivityText::name(Task task) {
  return TaskTitle::isNamed(task) ? MicrocodeNames::task(task) : TaskTitle::of(task);
}

std::string ActivityText::drive(const std::string& name, const DiabloLights& lights) {
  return name + light(" read", lights.isReading()) + light(" write", lights.isWriting()) + light(" seek", lights.isSeeking()) + ": " + place(lights);
}

std::string ActivityText::light(const std::string& name, bool lit) {
  return lit ? name : "";
}

std::string ActivityText::place(const DiabloLights& lights) {
  if (!lights.isLoaded()) {
    return "no pack";
  }
  if (lights.cylinder() == DiskActivity::UNKNOWN) {
    return "loaded";
  }
  return "cylinder " + std::to_string(lights.cylinder()) + SEPARATOR + "head " + std::to_string(lights.head()) + SEPARATOR + "sector " + std::to_string(lights.sector());
}

std::string ActivityText::grouped(int number) {
  const std::string digits = std::to_string(number);
  std::string       text;
  for (size_t index = 0; index < digits.size(); index++) {
    const size_t left = digits.size() - index;
    if (index > 0 && left % GROUP == 0) {
      text += ',';
    }
    text += digits[index];
  }
  return text;
}

InfoLine ActivityText::plain(InfoStyle style, const std::string& text) {
  return InfoLine(style, { MarkedRun(text, false) });
}
