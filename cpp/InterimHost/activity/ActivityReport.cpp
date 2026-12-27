#include "ActivityReport.hpp"

#include "activity/HeadsPlace.hpp"
#include "activity/TaskGroup.hpp"
#include "activity/TaskTitle.hpp"
#include "words/Octal.hpp"

#include <cmath>


const std::vector<Task> ActivityReport::GROUPS = { Task::EMULATOR, Task::DWT, Task::MRT, Task::KWD, Task::ETHER, Task::PART };

ActivityReport::ActivityReport(const AltoHardwareActivity& activity) :
  _groups(groupsOf(activity)),
  _drives(drivesOf(activity)),
  _ether(grouped(activity.taskCycles(Task::ETHER)) + " cycles"),
  _details(detailsOf(activity))
{
}

std::vector<ActivityGroup> ActivityReport::groupsOf(const AltoHardwareActivity& activity) {
  std::vector<ActivityGroup> groups;
  for (const Task task : GROUPS) {
    groups.emplace_back(TaskGroup::of(task), percentOf(TaskGroup::of(task), activity));
  }
  return groups;
}

int ActivityReport::percentOf(const std::string& group, const AltoHardwareActivity& activity) {
  int cycles = 0;
  for (int number = 0; number < Tasks::COUNT; number++) {
    const Task task = (Task) number;
    cycles += TaskGroup::of(task) == group ? activity.taskCycles(task) : 0;
  }
  return activity.frameCycles() == 0 ? 0 : (int) std::lround(100.0 * cycles / activity.frameCycles());
}

std::vector<ActivityDrive> ActivityReport::drivesOf(const AltoHardwareActivity& activity) {
  std::vector<ActivityDrive> drives = { diablo("DP0", activity.lights(DiskUnit::DP0)), diablo("DP1", activity.lights(DiskUnit::DP1)) };
  for (int drive = 0; drive < AltoHardwareActivity::TRIDENT_DRIVES; drive++) {
    if (activity.tridentLights(drive).isLoaded()) {
      drives.push_back(trident("Trident " + std::to_string(drive), activity.tridentLights(drive)));
    }
  }
  return drives;
}

ActivityDrive ActivityReport::diablo(const std::string& name, const DiabloLights& lights) {
  return ActivityDrive(name, { MarkedRun::lamp("read", lights.isReading()), MarkedRun::lamp("write", lights.isWriting()), MarkedRun::lamp("seek", lights.isSeeking()) }, HeadsPlace::of(lights).front());
}

ActivityDrive ActivityReport::trident(const std::string& name, const TridentLights& lights) {
  return ActivityDrive(name, { MarkedRun::lamp("read", lights.isReading()), MarkedRun::lamp("write", lights.isWriting()) }, "");
}

std::vector<ActivityDetail> ActivityReport::detailsOf(const AltoHardwareActivity& activity) {
  std::vector<ActivityDetail> details;
  for (int number = 0; number < Tasks::COUNT; number++) {
    const Task task = (Task) number;
    if (activity.isShown(task)) {
      details.emplace_back(TaskTitle::nameOf(task), grouped(activity.taskCycles(task)));
    }
  }
  details.emplace_back("Emulator MPC", Octal::text(activity.emulatorMPC()));
  details.emplace_back("Nova PC", Octal::text(activity.novaPC()));
  details.emplace_back("DAC samples", grouped(activity.dacSamples()));
  return details;
}

std::string ActivityReport::grouped(int number) {
  const std::string last = std::to_string(number % THOUSAND);
  return number < THOUSAND ? last : grouped(number / THOUSAND) + "," + std::string(3 - last.size(), '0') + last;
}

const std::vector<ActivityGroup>& ActivityReport::groups() const {
  return _groups;
}

const std::vector<ActivityDrive>& ActivityReport::drives() const {
  return _drives;
}

const std::string& ActivityReport::ether() const {
  return _ether;
}

const std::vector<ActivityDetail>& ActivityReport::details() const {
  return _details;
}

bool ActivityReport::operator==(const ActivityReport& other) const {
  return _groups == other._groups && _drives == other._drives && _ether == other._ether && _details == other._details;
}
