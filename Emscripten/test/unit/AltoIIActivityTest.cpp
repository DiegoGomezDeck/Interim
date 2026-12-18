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
#include "cpu/PriorityEncoder.hpp"
#include "display/DisplayController.hpp"
#include "cpu/Task.hpp"
#include "disk/DiskUnit.hpp"
#include "fakes/AudioSinkSpy.hpp"
#include "fakes/DiskPackFake.hpp"
#include "fakes/NOPMicroInstructionMemoryFake.hpp"
#include "fakes/ZeroConstantMemoryFake.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"
#include "input/InputDevices.hpp"
#include "memory/XMMainMemory.hpp"
#include "system/AltoII.hpp"

#include <vector>


static const int FIELD_CYCLES = (int) DisplayController::FIELD_CYCLES;
static const int NOVA_PC      = 6;

TEST_CASE("AltoIIActivity counts every cycle of an Alto whose microcode only loops in the emulator as the emulator's, the frame's cycles minus the other tasks' counted ones") {
  const int                           cycles = 1000;
  const NOPMicroInstructionMemoryFake microcode;
  const ZeroConstantMemoryFake        constants;
  InputDevices                        devices;
  AudioDAC                            dac(&devices);
  XMMainMemory                        mainMemory(&dac);
  AltoII                              alto(&microcode, &constants, &mainMemory, AltoII::DEFAULT_HOST_ADDRESS);
  AltoIIRunner                        runner(&alto);
  AltoIIActivity                      activity(&alto, &runner);
  runner.run(cycles);
  CHECK(activity.frameCycles() == cycles);
  CHECK(activity.taskCycles(Task::EMULATOR) == cycles);
  CHECK(activity.taskCycles(Task::KSEC) == 0);
  CHECK(activity.taskCycles(Task::DWT) == 0);
}

TEST_CASE("AltoIIActivity starts counting again for each frame") {
  const int                           firstFrame  = 1000;
  const int                           secondFrame = 500;
  const NOPMicroInstructionMemoryFake microcode;
  const ZeroConstantMemoryFake        constants;
  InputDevices                        devices;
  AudioDAC                            dac(&devices);
  XMMainMemory                        mainMemory(&dac);
  AltoII                              alto(&microcode, &constants, &mainMemory, AltoII::DEFAULT_HOST_ADDRESS);
  AltoIIRunner                        runner(&alto);
  AltoIIActivity                      activity(&alto, &runner);
  runner.run(firstFrame);
  activity.startFrame();
  runner.run(secondFrame);
  CHECK(activity.frameCycles() == secondFrame);
  CHECK(activity.taskCycles(Task::EMULATOR) == secondFrame);
}

TEST_CASE("AltoIIActivity shows the Nova PC, R6 of the emulator microcode ($PC in AltoCode24.mu, as ContrAlto 2's debugger reads it), and whether it moved since the frame started") {
  const unsigned short                pc = 0123456;
  const NOPMicroInstructionMemoryFake microcode;
  const ZeroConstantMemoryFake        constants;
  InputDevices                        devices;
  AudioDAC                            dac(&devices);
  XMMainMemory                        mainMemory(&dac);
  AltoII                              alto(&microcode, &constants, &mainMemory, AltoII::DEFAULT_HOST_ADDRESS);
  AltoIIRunner                        runner(&alto);
  AltoIIActivity                      activity(&alto, &runner);
  runner.run(FIELD_CYCLES);
  CHECK(activity.novaPC() == 0);
  CHECK(!activity.isNovaPCMoving());
  alto.loadableRegisters().loadR(NOVA_PC, pc);
  CHECK(activity.novaPC() == pc);
  CHECK(activity.isNovaPCMoving());
  activity.startFrame();
  CHECK(!activity.isNovaPCMoving());
}

TEST_CASE("AltoIIActivity shows the emulator's MPC, the address of its next microinstruction") {
  const NOPMicroInstructionMemoryFake microcode;
  const ZeroConstantMemoryFake        constants;
  InputDevices                        devices;
  AudioDAC                            dac(&devices);
  XMMainMemory                        mainMemory(&dac);
  AltoII                              alto(&microcode, &constants, &mainMemory, AltoII::DEFAULT_HOST_ADDRESS);
  AltoIIRunner                        runner(&alto);
  AltoIIActivity                      activity(&alto, &runner);
  runner.run(FIELD_CYCLES);
  CHECK(activity.emulatorMPC() == alto.processor().mpc(Task::EMULATOR));
}

TEST_CASE("AltoIIActivity loads a pack into the Alto through a counter, so the drive's lights show it loaded and where its heads are; a drive with no pack shows none") {
  const NOPMicroInstructionMemoryFake microcode;
  const ZeroConstantMemoryFake        constants;
  InputDevices                        devices;
  AudioDAC                            dac(&devices);
  XMMainMemory                        mainMemory(&dac);
  DiskPackFake                        pack;
  AltoII                              alto(&microcode, &constants, &mainMemory, AltoII::DEFAULT_HOST_ADDRESS);
  AltoIIRunner                        runner(&alto);
  AltoIIActivity                      activity(&alto, &runner);
  activity.loadPack(DiskUnit::DP0, &pack);
  runner.run(FIELD_CYCLES);
  CHECK(activity.lights(DiskUnit::DP0).isLoaded());
  CHECK(activity.lights(DiskUnit::DP0).cylinder() == 0);
  CHECK(!activity.lights(DiskUnit::DP0).isReading());
  CHECK(!activity.lights(DiskUnit::DP1).isLoaded());
}

TEST_CASE("AltoIIActivity connects an AudioSink to the Alto through a counter, so the DAC's samples reach it stamped with the Alto's cycle and are counted for the frame") {
  const int                           dacAddress = 0177776;
  const unsigned short                sample     = 0100000;
  const int                           cycles     = 5;
  const NOPMicroInstructionMemoryFake microcode;
  const ZeroConstantMemoryFake        constants;
  InputDevices                        devices;
  AudioDAC                            dac(&devices);
  XMMainMemory                        mainMemory(&dac);
  AudioSinkSpy                        sink;
  AltoII                              alto(&microcode, &constants, &mainMemory, AltoII::DEFAULT_HOST_ADDRESS);
  AltoIIRunner                        runner(&alto);
  AltoIIActivity                      activity(&alto, &runner);
  activity.connectAudioSink(&dac, &sink);
  runner.run(cycles);
  mainMemory.write(dacAddress, sample);
  CHECK(sink.cycles() == std::vector<long long>({cycles}));
  CHECK(sink.samples() == std::vector<unsigned short>({sample}));
  CHECK(activity.dacSamples() == 1);
  activity.startFrame();
  CHECK(activity.dacSamples() == 0);
}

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
  AltoII                    alto(&rom, &constants, &mainMemory, AltoII::DEFAULT_HOST_ADDRESS);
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
