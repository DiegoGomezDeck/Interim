#include "AltoHardwareActivity.hpp"

#include "activity/TaskTitle.hpp"
#include "cpu/MicrocodeNames.hpp"
#include "cpu/PriorityEncoder.hpp"


AltoHardwareActivity::AltoHardwareActivity(AltoHardware* alto) :
  _alto(alto),
  _tasks(),
  _disks(),
  _audio(),
  _countingFunctions(),
  _countingPacks(),
  _countingSink(NULL),
  _frameStartCycles(0),
  _frameStartNovaPC(0),
  _isTridentConnected(false)
{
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
  delete _countingSink;
}

void AltoHardwareActivity::countEveryTaskButTheEmulator() {
  for (int number = (int) Task::EMULATOR + 1; number < PriorityEncoder::TASK_COUNT; number++) {
    count((Task) number);
  }
}

void AltoHardwareActivity::count(Task task) {
  _countingFunctions.push_back(new CountingTaskSpecificFunctions(_alto->taskSpecificFunctions(task), task, &_tasks));
  _alto->connect(task, _countingFunctions.back());
}

void AltoHardwareActivity::loadPack(DiskUnit unit, DiskPack* pack) {
  const int drive = (int) unit;
  delete _countingPacks[drive];
  _countingPacks[drive] = new CountingDiskPack(pack, &_disks[drive]);
  _alto->loadPack(unit, _countingPacks[drive]);
}

void AltoHardwareActivity::connectTrident() {
  _alto->connectTrident();
  _isTridentConnected = true;
  count(Task::TRIDENT_OUTPUT);
  count(Task::TRIDENT_INPUT);
}

void AltoHardwareActivity::loadTridentPack(int drive, TridentPack* pack) {
  _alto->loadTridentPack(drive, pack);
}

void AltoHardwareActivity::connectAudioSink(AudioDAC* dac, AudioSink* sink) {
  delete _countingSink;
  _countingSink = new CountingAudioSink(sink, &_audio);
  dac->connect(_countingSink, _alto->clock());
}

int AltoHardwareActivity::frameCycles() const {
  return (int) (_alto->clock()->cycles() - _frameStartCycles);
}

int AltoHardwareActivity::taskCycles(Task task) const {
  if (task == Task::EMULATOR) {
    return frameCycles() - _tasks.countedCycles();
  }
  return _tasks.cycles(task);
}

bool AltoHardwareActivity::isShown(Task task) const {
  return hasBoardFor(task) || taskCycles(task) > 0;
}

bool AltoHardwareActivity::hasBoardFor(Task task) const {
  return MicrocodeNames::isTrident(task) ? _isTridentConnected : TaskTitle::isNamed(task);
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
  return DiabloLights(_countingPacks[drive] != NULL, _disks[drive], _tasks.cycles(Task::KWD));
}

int AltoHardwareActivity::dacSamples() const {
  return _audio.samples();
}

void AltoHardwareActivity::startFrame() {
  _tasks.clear();
  for (DiskActivity& disk : _disks) {
    disk.clear();
  }
  _audio.clear();
  _frameStartCycles = _alto->clock()->cycles();
  _frameStartNovaPC = novaPC();
}
