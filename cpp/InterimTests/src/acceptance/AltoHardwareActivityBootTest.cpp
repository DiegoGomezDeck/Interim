#include "doctest.h"

#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "activity/AltoHardwareActivity.hpp"
#include "activity/DiabloLights.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "cpu/PriorityEncoder.hpp"
#include "disk/DiskUnit.hpp"
#include "fakes/OrbitBoard.hpp"
#include "fakes/TridentBoard.hpp"
#include "files/DiskPackFile.hpp"
#include "files/ROMFolderPROMs.hpp"
#include "microcode/Task.hpp"
#include "microcode/Tasks.hpp"
#include "system/Alto.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoIIXMSystem.hpp"
#include "timing/AltoTiming.hpp"


TEST_SUITE_BEGIN("acceptance");

static const AltoIIXMSystem       ALTO_II_XM;
static const OneKRAMConfiguration ONE_K_RAM;

static const int FIELD_CYCLES = (int) AltoTiming::FIELD_CYCLES;

TEST_CASE("AltoHardwareActivity booting xmsmall.dsk: every frame's task cycles add up to the frame's, the sector, refresh and cursor tasks run, the disk word task reads drive 0 and the Nova PC moves" * doctest::skip(!AltoIIPROMs::present() || !AltoIIDisks::present("xmsmall.dsk"))) {
  const int            frames = 30;
  const ROMFolderPROMs proms(AltoIIPROMs::dispatchFolder(), ALTO_II_XM.promFolder());
  DiskPackFile         pack(AltoIIDisks::path("xmsmall.dsk"));
  Alto                 alto(&proms, &ALTO_II_XM, &ONE_K_RAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE, OrbitBoard::NONE);
  AltoHardwareActivity activity(alto.machine());
  alto.loadPack(DiskUnit::DP0, activity.counting(DiskUnit::DP0, &pack));
  bool added   = true;
  bool reading = false;
  bool moving  = false;
  for (int frame = 0; frame < frames; frame++) {
    activity.startFrame();
    alto.run(FIELD_CYCLES);
    int cycles = 0;
    for (int task = 0; task < Tasks::COUNT; task++) {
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
