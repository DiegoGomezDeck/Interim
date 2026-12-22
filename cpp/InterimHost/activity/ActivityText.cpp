#include "ActivityText.hpp"

#include "activity/DiskActivity.hpp"
#include "activity/TaskTitle.hpp"
#include "cpu/MicrocodeNames.hpp"
#include "cpu/PriorityEncoder.hpp"
#include "disk/DiskUnit.hpp"
#include "microcode/Tasks.hpp"
#include "words/Octal.hpp"


static const std::string SEPARATOR         = " · ";
static const std::string FIGURE_SPACE      = "\u2007";
static const std::string PUNCTUATION_SPACE = "\u2008";
static const int         GROUP             = 3;
static const size_t      CYCLES_DIGITS     = 6;
static const size_t      SAMPLES_DIGITS    = CYCLES_DIGITS;
static const size_t      MPC_DIGITS        = 4;
static const size_t      NOVA_PC_DIGITS    = 6;
static const size_t      CYLINDER_DIGITS   = 3;
static const size_t      SECTOR_DIGITS     = 2;

std::vector<InfoLine> ActivityText::of(const AltoHardwareActivity& activity, bool halted) {
  std::vector<InfoLine> lines = {
    plain(InfoStyle::HEADING, "Hardware activity, per frame"),
    plain(InfoStyle::DETAILS, "Emulator aid: a real Alto has no such lamps"),
    plain(InfoStyle::TEXT, halted ? "Halted" : "Running")
  };
  addTasks(&lines, activity);
  lines.push_back(pcs(activity));
  lines.push_back(drive("DP0", activity.lights(DiskUnit::DP0)));
  lines.push_back(drive("DP1", activity.lights(DiskUnit::DP1)));
  addTridents(&lines, activity);
  lines.push_back(plain(InfoStyle::TEXT, "DAC " + grouped(activity.dacSamples(), SAMPLES_DIGITS) + " samples/frame"));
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

InfoLine ActivityText::pcs(const AltoHardwareActivity& activity) {
  return InfoLine(InfoStyle::TEXT, {
    MarkedRun("Emulator MPC " + rightAligned(Octal::text(activity.emulatorMPC()), MPC_DIGITS) + SEPARATOR + "Nova PC " + rightAligned(Octal::text(activity.novaPC()), NOVA_PC_DIGITS) + " ", false),
    MarkedRun::lamp("moving", activity.isNovaPCMoving())
  });
}

std::vector<std::string> ActivityText::tasks(const AltoHardwareActivity& activity) {
  std::vector<std::string> shown;
  for (int number = 0; number < Tasks::COUNT; number++) {
    const Task task = (Task) number;
    if (activity.isShown(task)) {
      shown.push_back(name(task) + " " + grouped(activity.taskCycles(task), CYCLES_DIGITS));
    }
  }
  return shown;
}

std::string ActivityText::name(Task task) {
  return TaskTitle::isNamed(task) ? MicrocodeNames::task(task) : TaskTitle::of(task);
}

InfoLine ActivityText::drive(const std::string& name, const DiabloLights& lights) {
  return InfoLine(InfoStyle::TEXT, {
    MarkedRun(name + " ", false),
    MarkedRun::lamp("read", lights.isReading()),
    MarkedRun(" ", false),
    MarkedRun::lamp("write", lights.isWriting()),
    MarkedRun(" ", false),
    MarkedRun::lamp("seek", lights.isSeeking()),
    MarkedRun(": " + place(lights), false)
  });
}

InfoLine ActivityText::trident(const std::string& name, const TridentLights& lights) {
  return InfoLine(InfoStyle::TEXT, {
    MarkedRun(name + " ", false),
    MarkedRun::lamp("read", lights.isReading()),
    MarkedRun(" ", false),
    MarkedRun::lamp("write", lights.isWriting())
  });
}

void ActivityText::addTridents(std::vector<InfoLine>* lines, const AltoHardwareActivity& activity) {
  for (int drive = 0; drive < AltoHardwareActivity::TRIDENT_DRIVES; drive++) {
    if (activity.tridentLights(drive).isLoaded()) {
      lines->push_back(trident("Trident " + std::to_string(drive), activity.tridentLights(drive)));
    }
  }
}

std::string ActivityText::place(const DiabloLights& lights) {
  if (!lights.isLoaded()) {
    return "no pack";
  }
  if (lights.cylinder() == DiskActivity::UNKNOWN) {
    return "loaded";
  }
  return "cylinder " + rightAligned(std::to_string(lights.cylinder()), CYLINDER_DIGITS) + SEPARATOR + "head " + std::to_string(lights.head()) + SEPARATOR + "sector " + rightAligned(std::to_string(lights.sector()), SECTOR_DIGITS);
}

std::string ActivityText::grouped(int number, size_t digitsWide) {
  const std::string digits     = std::to_string(number);
  const size_t      places     = digits.size() > digitsWide ? digits.size() : digitsWide;
  const size_t      firstDigit = places - digits.size();
  std::string       text;
  for (size_t place = 0; place < places; place++) {
    const size_t left = places - place;
    if (place > 0 && left % GROUP == 0) {
      text += place > firstDigit ? "," : PUNCTUATION_SPACE;
    }
    if (place < firstDigit) {
      text += FIGURE_SPACE;
    }
    else {
      text += digits[place - firstDigit];
    }
  }
  return text;
}

std::string ActivityText::rightAligned(const std::string& digits, size_t digitsWide) {
  std::string text;
  for (size_t place = digits.size(); place < digitsWide; place++) {
    text += FIGURE_SPACE;
  }
  return text + digits;
}

InfoLine ActivityText::plain(InfoStyle style, const std::string& text) {
  return InfoLine(style, { MarkedRun(text, false) });
}
