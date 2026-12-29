#include "ActivityReport.hpp"

#include "activity/GroupedDigits.hpp"
#include "activity/HeadsPlace.hpp"
#include "activity/TaskGroup.hpp"
#include "activity/TaskTitle.hpp"
#include "words/Octal.hpp"


ActivityReport::ActivityReport(const AltoHardwareActivity& activity) :
  _groups(groupsOf(activity)),
  _drives(drivesOf(activity)),
  _ether(GroupedDigits::of(activity.taskCycles(Task::ETHER)) + " cycles"),
  _details(detailsOf(activity))
{
}

std::vector<ActivityGroup> ActivityReport::groupsOf(const AltoHardwareActivity& activity) {
  std::vector<ActivityGroup> groups;
  for (const std::string& group : TaskGroup::all()) {
    groups.push_back(ActivityGroup(group, activity.groupPercent(group)));
  }
  return groups;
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
      details.push_back(ActivityDetail(TaskTitle::nameOf(task), GroupedDigits::of(activity.taskCycles(task))));
    }
  }
  details.push_back(ActivityDetail("Emulator MPC", Octal::text(activity.emulatorMPC())));
  details.push_back(ActivityDetail("Nova PC", Octal::text(activity.novaPC())));
  details.push_back(ActivityDetail("DAC samples", GroupedDigits::of(activity.dacSamples())));
  return details;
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
