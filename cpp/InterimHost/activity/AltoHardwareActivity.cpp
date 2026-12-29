#include "AltoHardwareActivity.hpp"

#include "SharedMath.hpp"
#include "activity/TaskGroup.hpp"
#include "activity/TaskTitle.hpp"
#include "cpu/PriorityEncoder.hpp"
#include "microcode/Tasks.hpp"
#include "words/Conversions.hpp"


AltoHardwareActivity::AltoHardwareActivity(AltoHardware* alto) :
  _alto(alto),
  _tasks(),
  _audio(),
  _countingFunctions(),
  _countingPacks(),
  _countingSinks(),
  _frameStartCycles(0),
  _frameStartNovaPC(0)
{
  for (int drive = 0; drive < DRIVES; drive++) {
    _disks[drive]    = new DiskActivity();
    _isLoaded[drive] = false;
  }
  for (int drive = 0; drive < TRIDENT_DRIVES; drive++) {
    _tridents[drive]        = new DiskActivity();
    _isTridentLoaded[drive] = false;
  }
  countEveryTaskButTheEmulator();
  startFrame();
}

AltoHardwareActivity::~AltoHardwareActivity() {
  for (CountingTaskSpecificFunctions* functions : _countingFunctions) {
    delete functions;
  }
  for (CountingDiskPack* pack : _countingPacks) {
    delete pack;
  }
  for (CountingAudioSink* sink : _countingSinks) {
    delete sink;
  }
  for (const DiskActivity* disk : _disks) {
    delete disk;
  }
  for (const DiskActivity* trident : _tridents) {
    delete trident;
  }
}

void AltoHardwareActivity::countEveryTaskButTheEmulator() {
  for (int number = (int) Task::EMULATOR + 1; number < Tasks::COUNT; number++) {
    count((Task) number);
  }
}

void AltoHardwareActivity::count(Task task) {
  _countingFunctions.push_back(new CountingTaskSpecificFunctions(_alto->taskSpecificFunctions(task), task, &_tasks));
  _alto->connect(task, _countingFunctions.back());
}

DiskPack* AltoHardwareActivity::counting(DiskUnit unit, DiskPack* pack) {
  const int drive  = (int) unit;
  _isLoaded[drive] = true;
  return counting(pack, _disks[drive]);
}

DiskPack* AltoHardwareActivity::countingTrident(int drive, DiskPack* pack) {
  _isTridentLoaded[drive] = true;
  return counting(pack, _tridents[drive]);
}

DiskPack* AltoHardwareActivity::counting(DiskPack* pack, DiskActivity* activity) {
  _countingPacks.push_back(new CountingDiskPack(pack, activity));
  return _countingPacks.back();
}

AudioSink* AltoHardwareActivity::counting(AudioSink* sink) {
  _countingSinks.push_back(new CountingAudioSink(sink, &_audio));
  return _countingSinks.back();
}

int AltoHardwareActivity::frameCycles() const {
  return Conversions::lowIntOf(_alto->clock()->cycles() - _frameStartCycles);
}

int AltoHardwareActivity::taskCycles(Task task) const {
  if (task == Task::EMULATOR) {
    return frameCycles() - _tasks.countedCycles();
  }
  return _tasks.cycles(task);
}

int AltoHardwareActivity::groupCycles(const std::string& group) const {
  int cycles = 0;
  for (int number = 0; number < Tasks::COUNT; number++) {
    const Task task = (Task) number;
    cycles += TaskGroup::of(task) == group ? taskCycles(task) : 0;
  }
  return cycles;
}

int AltoHardwareActivity::groupPercent(const std::string& group) const {
  return frameCycles() == 0 ? 0 : SharedMath::roundToInt(100.0 * groupCycles(group) / frameCycles());
}

bool AltoHardwareActivity::isShown(Task task) const {
  return hasBoardFor(task) || taskCycles(task) > 0;
}

bool AltoHardwareActivity::hasBoardFor(Task task) const {
  return TaskTitle::isNamed(task) && !_alto->lacksBoardOf(task);
}

int AltoHardwareActivity::emulatorMPC() const {
  return _alto->processor().mpc(Task::EMULATOR);
}

int AltoHardwareActivity::novaPC() const {
  return _alto->processor().registers().r(NOVA_PC);
}

bool AltoHardwareActivity::isNovaPCMoving() const {
  return novaPC() != _frameStartNovaPC;
}

DiabloLights AltoHardwareActivity::lights(DiskUnit unit) const {
  const int drive = (int) unit;
  return DiabloLights(_isLoaded[drive], *_disks[drive], _tasks.cycles(Task::KWD));
}

TridentLights AltoHardwareActivity::tridentLights(int drive) const {
  return TridentLights(_isTridentLoaded[drive], *_tridents[drive]);
}

int AltoHardwareActivity::dacSamples() const {
  return _audio.samples();
}

void AltoHardwareActivity::startFrame() {
  _tasks.clear();
  for (DiskActivity* const disk : _disks) {
    disk->clear();
  }
  for (DiskActivity* const trident : _tridents) {
    trident->clear();
  }
  _audio.clear();
  _frameStartCycles = _alto->clock()->cycles();
  _frameStartNovaPC = novaPC();
}
