#include "doctest.h"

#include "AltoIIActivity.hpp"
#include "AltoIIRunner.hpp"
#include "DiabloLights.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/NewDispatchPROMFile.hpp"
#include "audio/AudioDAC.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "cpu/PriorityEncoder.hpp"
#include "disk/DiskUnit.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"
#include "input/InputDevices.hpp"
#include "memory/XMMainMemory.hpp"
#include "microcode/Task.hpp"
#include "system/AltoII.hpp"
#include "system/AltoIIXMSystemType.hpp"
#include "timing/AltoTiming.hpp"


TEST_SUITE_BEGIN("acceptance");

static const AltoIIXMSystemType   ALTO_II_XM;
static const OneKRAMConfiguration ONE_K_RAM;

static const int FIELD_CYCLES = (int) AltoTiming::FIELD_CYCLES;

TEST_CASE("AltoIIActivity booting xmsmall.dsk: every frame's task cycles add up to the frame's, the sector, refresh and cursor tasks run, the disk word task reads drive 0 and the Nova PC moves" * doctest::skip(!AltoIIPROMs::present() || !AltoIIDisks::present("xmsmall.dsk"))) {
  const int                 frames = 30;
  const PROMImageFiles      proms(AltoIIPROMs::folder());
  const MicroInstructionROM rom(&proms);
  const ConstantROM         constants(&proms);
  const NewDispatchPROMFile dispatch;
  DiskPackFile              pack(AltoIIDisks::path("xmsmall.dsk"));
  InputDevices              devices;
  AudioDAC                  dac(&devices);
  XMMainMemory              mainMemory(&dac);
  AltoII                    alto(&rom, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, AltoII::DEFAULT_HOST_ADDRESS);
  AltoIIRunner              runner(&alto);
  AltoIIActivity            activity(&alto, &runner);
  alto.configureDispatchPROM(dispatch.prom());
  activity.loadPack(DiskUnit::DP0, &pack);
  bool added   = true;
  bool reading = false;
  bool moving  = false;
  for (int frame = 0; frame < frames; frame++) {
    activity.startFrame();
    runner.run(FIELD_CYCLES);
    int cycles = 0;
    for (int task = 0; task < PriorityEncoder::TASK_COUNT; task++) {
      cycles += activity.taskCycles((Task) task);
    }
    added   = added && cycles == FIELD_CYCLES;
    reading = reading || activity.lights(DiskUnit::DP0).isReading();
    moving  = moving || activity.isNovaPCMoving();
  }
  CHECK(added);
  CHECK(activity.taskCycles(Task::EMULATOR) > 0);
  CHECK(activity.taskCycles(Task::KSEC) > 0);
  CHECK(activity.taskCycles(Task::MRT) > 0);
  CHECK(activity.taskCycles(Task::CURT) > 0);
  CHECK(reading);
  CHECK(moving);
}

TEST_SUITE_END();
