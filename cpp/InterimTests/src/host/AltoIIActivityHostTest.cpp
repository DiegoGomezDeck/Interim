#include "doctest.h"

#include "AltoIIActivity.hpp"
#include "AltoIIRunner.hpp"
#include "DiabloLights.hpp"
#include "audio/AudioDAC.hpp"
#include "cpu/NoDispatchPROM.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "disk/DiskUnit.hpp"
#include "fakes/AudioSinkSpy.hpp"
#include "fakes/DiskPackFake.hpp"
#include "fakes/NOPMicroInstructionMemoryFake.hpp"
#include "fakes/ZeroConstantMemoryFake.hpp"
#include "input/InputDevices.hpp"
#include "memory/XMMainMemory.hpp"
#include "microcode/Task.hpp"
#include "system/AltoII.hpp"
#include "system/AltoIIXMSystemType.hpp"
#include "timing/AltoTiming.hpp"

#include <vector>


static const AltoIIXMSystemType   ALTO_II_XM;
static const OneKRAMConfiguration ONE_K_RAM;
static const NoDispatchPROM       NO_DISPATCH_PROM;

static const int FIELD_CYCLES = (int) AltoTiming::FIELD_CYCLES;
static const int NOVA_PC      = 6;

TEST_CASE("AltoIIActivity counts every cycle of an Alto whose microcode only loops in the emulator as the emulator's, the frame's cycles minus the other tasks' counted ones") {
  const int                           cycles = 1000;
  const NOPMicroInstructionMemoryFake microcode;
  const ZeroConstantMemoryFake        constants;
  InputDevices                        devices;
  AudioDAC                            dac(&devices);
  XMMainMemory                        mainMemory(&dac);
  AltoII                              alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoII::DEFAULT_HOST_ADDRESS);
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
  AltoII                              alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoII::DEFAULT_HOST_ADDRESS);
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
  AltoII                              alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoII::DEFAULT_HOST_ADDRESS);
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
  AltoII                              alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoII::DEFAULT_HOST_ADDRESS);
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
  AltoII                              alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoII::DEFAULT_HOST_ADDRESS);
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
  AltoII                              alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoII::DEFAULT_HOST_ADDRESS);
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
