#include "doctest.h"

#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIHashes.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "activity/CountingDiskPack.hpp"
#include "activity/CountingTaskSpecificFunctions.hpp"
#include "activity/DiskActivity.hpp"
#include "activity/TaskActivity.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "cpu/PriorityEncoder.hpp"
#include "disk/DiskPack.hpp"
#include "disk/DiskUnit.hpp"
#include "fakes/OrbitBoard.hpp"
#include "fakes/TridentBoard.hpp"
#include "files/DiskPackFile.hpp"
#include "files/ROMFolderPROMs.hpp"
#include "hashing/FNV1a.hpp"
#include "microcode/Task.hpp"
#include "microcode/Tasks.hpp"
#include "progress/CycleProgress.hpp"
#include "progress/SteadyClock.hpp"
#include "system/Alto.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoIIXMSystem.hpp"

#include <iostream>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const AltoIIXMSystem       ALTO_II_XM;
static const OneKRAMConfiguration ONE_K_RAM;

static const bool WITHOUT_XMSMALL = !AltoIIPROMs::present() || !AltoIIDisks::present("xmsmall.dsk");

static std::vector<CountingTaskSpecificFunctions*> countEveryTask(AltoHardware& alto, TaskActivity* activity) {
  std::vector<CountingTaskSpecificFunctions*> counting;
  for (int number = 0; number < Tasks::COUNT; number++) {
    const Task task = (Task) number;
    counting.push_back(new CountingTaskSpecificFunctions(alto.taskSpecificFunctions(task), task, activity));
    alto.connect(task, counting.back());
  }
  return counting;
}

class XMSmallBoot {
private:
  const ROMFolderPROMs _proms;
  DiskPackFile         _pack;
  Alto                 _alto;

public:
  XMSmallBoot() :
    _proms(AltoIIPROMs::dispatchFolder(), ALTO_II_XM.promFolder()),
    _pack(AltoIIDisks::path("xmsmall.dsk")),
    _alto(&_proms, &ALTO_II_XM, &ONE_K_RAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE, OrbitBoard::NONE)
  {
    _alto.loadPack(DiskUnit::DP0, &_pack);
  }

  AltoHardware& alto() {
    return *_alto.machine();
  }

  DiskPack& pack() {
    return _pack;
  }

  unsigned int run(int cycles) {
    SteadyClock   clock;
    CycleProgress progress(std::cout, clock, cycles, CycleProgress::TEN_MILLION);
    FNV1a         trace;
    for (int cycle = 0; cycle < cycles; cycle++) {
      AltoIIHashes::addState(trace, _alto.machine()->processor());
      _alto.machine()->cycle();
      progress.cycled();
    }
    AltoIIHashes::addState(trace, _alto.machine()->processor());
    return trace.hash();
  }

  unsigned int memory() const {
    return AltoIIHashes::memory(*_alto.mainMemory());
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
