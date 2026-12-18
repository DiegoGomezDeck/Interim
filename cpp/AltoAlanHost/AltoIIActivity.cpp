#include "AltoIIActivity.hpp"

#include "cpu/PriorityEncoder.hpp"


AltoIIActivity::AltoIIActivity(AltoII* alto, const AltoIIRunner* runner) :
  _alto(alto),
  _runner(runner),
  _tasks(),
  _disks(),
  _audio(),
  _countingFunctions(),
  _countingPacks(),
  _countingSink(NULL),
  _frameStartCycles(0),
  _frameStartNovaPC(0)
{
  countEveryTaskButTheEmulator();
  startFrame();
}

AltoIIActivity::~AltoIIActivity() {
  for (CountingTaskSpecificFunctions* functions : _countingFunctions) {
    delete functions;
  }
  for (CountingDiskPack* pack : _countingPacks) {
    delete pack;
  }
  delete _countingSink;
}

void AltoIIActivity::countEveryTaskButTheEmulator() {
  for (int number = (int) Task::EMULATOR + 1; number < PriorityEncoder::TASK_COUNT; number++) {
    const Task task = (Task) number;
    _countingFunctions.push_back(new CountingTaskSpecificFunctions(_alto->taskSpecificFunctions(task), task, &_tasks));
    _alto->connect(task, _countingFunctions.back());
  }
}

void AltoIIActivity::loadPack(DiskUnit unit, DiskPack* pack) {
  const int drive = (int) unit;
  delete _countingPacks[drive];
  _countingPacks[drive] = new CountingDiskPack(pack, &_disks[drive]);
  _alto->loadPack(unit, _countingPacks[drive]);
}

void AltoIIActivity::connectAudioSink(AudioDAC* dac, AudioSink* sink) {
  delete _countingSink;
  _countingSink = new CountingAudioSink(sink, &_audio);
  dac->connect(_countingSink, _alto->clock());
}

int AltoIIActivity::frameCycles() const {
  return (int) (_runner->cycles() - _frameStartCycles);
}

int AltoIIActivity::taskCycles(Task task) const {
  if (task == Task::EMULATOR) {
    return frameCycles() - _tasks.countedCycles();
  }
  return _tasks.cycles(task);
}

int AltoIIActivity::emulatorMPC() const {
  return _alto->processor().mpc(Task::EMULATOR);
}

int AltoIIActivity::novaPC() const {
  return _alto->processor().registers().r(NOVA_PC);
}

bool AltoIIActivity::isNovaPCMoving() const {
  return novaPC() != _frameStartNovaPC;
}

DiabloLights AltoIIActivity::lights(DiskUnit unit) const {
  const int drive = (int) unit;
  return DiabloLights(_countingPacks[drive] != NULL, _disks[drive], _tasks.cycles(Task::KWD));
}

int AltoIIActivity::dacSamples() const {
  return _audio.samples();
}

void AltoIIActivity::startFrame() {
  _tasks.clear();
  for (DiskActivity& disk : _disks) {
    disk.clear();
  }
  _audio.clear();
  _frameStartCycles = _runner->cycles();
  _frameStartNovaPC = novaPC();
}
