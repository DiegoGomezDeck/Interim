#include "doctest.h"

#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIHashes.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/NewDispatchPROMFile.hpp"
#include "activity/CountingDiskPack.hpp"
#include "activity/CountingTaskSpecificFunctions.hpp"
#include "activity/DiskActivity.hpp"
#include "activity/TaskActivity.hpp"
#include "audio/AudioDAC.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "cpu/PriorityEncoder.hpp"
#include "disk/DiskPack.hpp"
#include "disk/DiskUnit.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"
#include "hashing/FNV1a.hpp"
#include "input/InputDevices.hpp"
#include "memory/XMMainMemory.hpp"
#include "microcode/Task.hpp"
#include "progress/CycleProgress.hpp"
#include "progress/SteadyClock.hpp"
#include "system/AltoII.hpp"
#include "system/AltoIIXMSystemType.hpp"

#include <iostream>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const AltoIIXMSystemType   ALTO_II_XM;
static const OneKRAMConfiguration ONE_K_RAM;

static const bool WITHOUT_XMSMALL = !AltoIIPROMs::present() || !AltoIIDisks::present("xmsmall.dsk");

static std::vector<CountingTaskSpecificFunctions*> countEveryTask(AltoII& alto, TaskActivity* activity) {
  std::vector<CountingTaskSpecificFunctions*> counting;
  for (int number = 0; number < PriorityEncoder::TASK_COUNT; number++) {
    const Task task = (Task) number;
    counting.push_back(new CountingTaskSpecificFunctions(alto.taskSpecificFunctions(task), task, activity));
    alto.connect(task, counting.back());
  }
  return counting;
}

class XMSmallBoot {
private:
  const PROMImageFiles      _proms;
  const MicroInstructionROM _rom;
  const ConstantROM         _constants;
  const NewDispatchPROMFile _dispatch;
  DiskPackFile              _pack;
  InputDevices              _devices;
  AudioDAC                  _dac;
  XMMainMemory              _mainMemory;
  AltoII                    _alto;

public:
  XMSmallBoot() :
    _proms(AltoIIPROMs::folder()),
    _rom(&_proms),
    _constants(&_proms),
    _dispatch(),
    _pack(AltoIIDisks::path("xmsmall.dsk")),
    _devices(),
    _dac(&_devices),
    _mainMemory(&_dac),
    _alto(&_rom, &_constants, &_mainMemory, &ALTO_II_XM, &ONE_K_RAM, AltoII::DEFAULT_HOST_ADDRESS)
  {
    _alto.configureDispatchPROM(_dispatch.prom());
    _alto.loadPack(DiskUnit::DP0, &_pack);
    _alto.connectMouse(_devices.mouse());
  }

  AltoII& alto() {
    return _alto;
  }

  DiskPack& pack() {
    return _pack;
  }

  unsigned int run(int cycles) {
    SteadyClock   clock;
    CycleProgress progress(std::cout, clock, cycles, CycleProgress::TEN_MILLION);
    FNV1a         trace;
    for (int cycle = 0; cycle < cycles; cycle++) {
      AltoIIHashes::addState(trace, _alto.processor());
      _alto.cycle();
      progress.cycled();
    }
    AltoIIHashes::addState(trace, _alto.processor());
    return trace.hash();
  }

  unsigned int memory() const {
    return AltoIIHashes::memory(_mainMemory);
  }

};

TEST_CASE("Alto II activity booting xmsmall.dsk with every task's functions and the pack decorated by counters: 40000000 microcycles run as they run without them, the processor in the same state at every cycle and the memory the same at the end, and every cycle is counted once, for the task that executed it" * doctest::skip(WITHOUT_XMSMALL)) {
  const int        cycles = 40000000;
  XMSmallBoot      undecorated;
  XMSmallBoot      decorated;
  DiskActivity     diskActivity;
  CountingDiskPack countingPack(&decorated.pack(), &diskActivity);
  TaskActivity     taskActivity;
  decorated.alto().loadPack(DiskUnit::DP0, &countingPack);
  const std::vector<CountingTaskSpecificFunctions*> counting = countEveryTask(decorated.alto(), &taskActivity);
  CHECK(decorated.run(cycles) == undecorated.run(cycles));
  CHECK(decorated.memory() == undecorated.memory());
  CHECK(taskActivity.countedCycles() == cycles);
  CHECK(taskActivity.cycles(Task::EMULATOR) > 0);
  CHECK(taskActivity.cycles(Task::KSEC) > 0);
  CHECK(taskActivity.cycles(Task::KWD) > 0);
  CHECK(taskActivity.cycles(Task::DWT) > 0);
  CHECK(taskActivity.cycles(Task::MRT) > 0);
  CHECK(taskActivity.cycles(Task::PART) == 0);
  CHECK(diskActivity.wordsRead() > 0);
  CHECK(diskActivity.wordsWritten() > 0);
  CHECK(diskActivity.cylinderChanges() > 0);
  for (CountingTaskSpecificFunctions* functions : counting) {
    delete functions;
  }
}

TEST_SUITE_END();
