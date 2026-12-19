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
#include "cpu/PriorityEncoder.hpp"
#include "cpu/Task.hpp"
#include "disk/DiskUnit.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"
#include "input/InputDevices.hpp"
#include "memory/XMMainMemory.hpp"
#include "progress/CycleProgress.hpp"
#include "progress/SteadyClock.hpp"
#include "system/AltoII.hpp"

#include <iostream>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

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

static void run(AltoII& alto, int cycles) {
  SteadyClock   clock;
  CycleProgress progress(std::cout, clock, cycles, CycleProgress::TEN_MILLION);
  for (int cycle = 0; cycle < cycles; cycle++) {
    alto.cycle();
    progress.cycled();
  }
}

TEST_CASE("Alto II activity booting xmsmall.dsk with every task's functions and the pack decorated by counters: 40000000 microcycles end in ContrAlto 2's state and memory, as without them, and every cycle is counted once, for the task that executed it" * doctest::skip(WITHOUT_XMSMALL)) {
  const int                 cycles          = 40000000;
  const unsigned int        contrAltoState  = 0xC5E4C223u;
  const unsigned int        contrAltoMemory = 0xC4E18DDEu;
  const PROMImageFiles      proms(AltoIIPROMs::folder());
  const MicroInstructionROM rom(&proms);
  const ConstantROM         constants(&proms);
  const NewDispatchPROMFile dispatch;
  DiskPackFile              pack(AltoIIDisks::path("xmsmall.dsk"));
  DiskActivity              diskActivity;
  CountingDiskPack          countingPack(&pack, &diskActivity);
  InputDevices              devices;
  AudioDAC                  dac(&devices);
  XMMainMemory              mainMemory(&dac);
  TaskActivity              taskActivity;
  AltoII                    alto(&rom, &constants, &mainMemory, AltoII::DEFAULT_HOST_ADDRESS);
  alto.configureDispatchPROM(dispatch.prom());
  alto.loadPack(DiskUnit::DP0, &countingPack);
  alto.connectMouse(devices.mouse());
  const std::vector<CountingTaskSpecificFunctions*> counting = countEveryTask(alto, &taskActivity);
  run(alto, cycles);
  CHECK(AltoIIHashes::state(alto.processor()) == contrAltoState);
  CHECK(AltoIIHashes::memory(mainMemory) == contrAltoMemory);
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
