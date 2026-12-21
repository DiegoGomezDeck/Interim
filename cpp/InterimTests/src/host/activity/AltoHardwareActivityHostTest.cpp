#include "doctest.h"

#include "activity/AltoHardwareActivity.hpp"
#include "activity/DiabloLights.hpp"
#include "audio/AudioDAC.hpp"
#include "cpu/NoDispatchPROM.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "disk/DiskUnit.hpp"
#include "fakes/AudioSinkSpy.hpp"
#include "fakes/DiskPackFake.hpp"
#include "fakes/IOAreaFake.hpp"
#include "fakes/NOPMicroInstructionMemoryFake.hpp"
#include "fakes/TridentMicroInstructionMemoryFake.hpp"
#include "fakes/TridentPackFake.hpp"
#include "fakes/TridentReadMicroInstructionMemoryFake.hpp"
#include "fakes/ZeroConstantMemoryFake.hpp"
#include "input/InputDevices.hpp"
#include "memory/XMMainMemory.hpp"
#include "microcode/Task.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoIIXMSystemType.hpp"
#include "timing/AltoTiming.hpp"
#include "trident/TridentGeometry.hpp"

#include <vector>


static const AltoIIXMSystemType   ALTO_II_XM;
static const OneKRAMConfiguration ONE_K_RAM;
static const NoDispatchPROM       NO_DISPATCH_PROM;

static const int FIELD_CYCLES = (int) AltoTiming::FIELD_CYCLES;
static const int NOVA_PC      = 6;

static const unsigned int   L_FROM_STATUS_AT_3   = 2u << 20 | 010u << 12 | 1u << 10 | 3u;
static const unsigned short NOT_ON_LINE_OR_READY = 0006000;
static const unsigned short RUN_ENABLE_ON        = 040;
static const int            STARTF_FROM_R5       = 5;
static const int            TRIDENT_START_CYCLES = 12;

TEST_CASE("AltoHardwareActivity counts every cycle of an Alto whose microcode only loops in the emulator as the emulator's, the frame's cycles minus the other tasks' counted ones") {
  const int                           cycles = 1000;
  const NOPMicroInstructionMemoryFake microcode;
  const ZeroConstantMemoryFake        constants;
  InputDevices                        devices;
  AudioDAC                            dac(&devices);
  XMMainMemory                        mainMemory(&dac);
  AltoHardware                        alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  AltoHardwareActivity                activity(&alto);
  alto.run(cycles);
  CHECK(activity.frameCycles() == cycles);
  CHECK(activity.taskCycles(Task::EMULATOR) == cycles);
  CHECK(activity.taskCycles(Task::KSEC) == 0);
  CHECK(activity.taskCycles(Task::DWT) == 0);
}

TEST_CASE("AltoHardwareActivity starts counting again for each frame") {
  const int                           firstFrame  = 1000;
  const int                           secondFrame = 500;
  const NOPMicroInstructionMemoryFake microcode;
  const ZeroConstantMemoryFake        constants;
  InputDevices                        devices;
  AudioDAC                            dac(&devices);
  XMMainMemory                        mainMemory(&dac);
  AltoHardware                        alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  AltoHardwareActivity                activity(&alto);
  alto.run(firstFrame);
  activity.startFrame();
  alto.run(secondFrame);
  CHECK(activity.frameCycles() == secondFrame);
  CHECK(activity.taskCycles(Task::EMULATOR) == secondFrame);
}

TEST_CASE("AltoHardwareActivity shows the Nova PC, R6 of the emulator microcode ($PC in AltoCode24.mu, as ContrAlto 2's debugger reads it), and whether it moved since the frame started") {
  const unsigned short                pc = 0123456;
  const NOPMicroInstructionMemoryFake microcode;
  const ZeroConstantMemoryFake        constants;
  InputDevices                        devices;
  AudioDAC                            dac(&devices);
  XMMainMemory                        mainMemory(&dac);
  AltoHardware                        alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  AltoHardwareActivity                activity(&alto);
  alto.run(FIELD_CYCLES);
  CHECK(activity.novaPC() == 0);
  CHECK(!activity.isNovaPCMoving());
  alto.loadableRegisters().loadR(NOVA_PC, pc);
  CHECK(activity.novaPC() == pc);
  CHECK(activity.isNovaPCMoving());
  activity.startFrame();
  CHECK(!activity.isNovaPCMoving());
}

TEST_CASE("AltoHardwareActivity shows the emulator's MPC, the address of its next microinstruction") {
  const NOPMicroInstructionMemoryFake microcode;
  const ZeroConstantMemoryFake        constants;
  InputDevices                        devices;
  AudioDAC                            dac(&devices);
  XMMainMemory                        mainMemory(&dac);
  AltoHardware                        alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  AltoHardwareActivity                activity(&alto);
  alto.run(FIELD_CYCLES);
  CHECK(activity.emulatorMPC() == alto.processor().mpc(Task::EMULATOR));
}

TEST_CASE("AltoHardwareActivity loads a pack into the Alto through a counter, so the drive's lights show it loaded and where its heads are; a drive with no pack shows none") {
  const NOPMicroInstructionMemoryFake microcode;
  const ZeroConstantMemoryFake        constants;
  InputDevices                        devices;
  AudioDAC                            dac(&devices);
  XMMainMemory                        mainMemory(&dac);
  DiskPackFake                        pack;
  AltoHardware                        alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  AltoHardwareActivity                activity(&alto);
  activity.loadPack(DiskUnit::DP0, &pack);
  alto.run(FIELD_CYCLES);
  CHECK(activity.lights(DiskUnit::DP0).isLoaded());
  CHECK(activity.lights(DiskUnit::DP0).cylinder() == 0);
  CHECK(!activity.lights(DiskUnit::DP0).isReading());
  CHECK(!activity.lights(DiskUnit::DP1).isLoaded());
}

TEST_CASE("AltoHardwareActivity connects an AudioSink to the Alto through a counter, so the DAC's samples reach it stamped with the Alto's cycle and are counted for the frame") {
  const int                           dacAddress = 0177776;
  const unsigned short                sample     = 0100000;
  const int                           cycles     = 5;
  const NOPMicroInstructionMemoryFake microcode;
  const ZeroConstantMemoryFake        constants;
  InputDevices                        devices;
  AudioDAC                            dac(&devices);
  XMMainMemory                        mainMemory(&dac);
  AudioSinkSpy                        sink;
  AltoHardware                        alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  AltoHardwareActivity                activity(&alto);
  activity.connectAudioSink(&dac, &sink);
  alto.run(cycles);
  mainMemory.write(dacAddress, sample);
  CHECK(sink.cycles() == std::vector<long long>({cycles}));
  CHECK(sink.samples() == std::vector<unsigned short>({sample}));
  CHECK(activity.dacSamples() == 1);
  activity.startFrame();
  CHECK(activity.dacSamples() == 0);
}

TEST_CASE("AltoHardwareActivity connects a Trident board and keeps counting the cycles of its tasks: the emulator's STARTF with AC0 40B wakes task 3, which runs and is counted") {
  const TridentMicroInstructionMemoryFake microcode(L_FROM_STATUS_AT_3);
  const ZeroConstantMemoryFake            constants;
  InputDevices                            devices;
  AudioDAC                                dac(&devices);
  XMMainMemory                            mainMemory(&dac);
  AltoHardware                            alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  AltoHardwareActivity                    activity(&alto);
  activity.connectTrident();
  alto.loadableRegisters().loadR(STARTF_FROM_R5, RUN_ENABLE_ON);
  alto.run(TRIDENT_START_CYCLES);
  CHECK(alto.processor().currentTask() == Task::TRIDENT_OUTPUT);
  CHECK(activity.taskCycles(Task::TRIDENT_OUTPUT) > 0);
}

TEST_CASE("AltoHardwareActivity loads a Trident pack into a drive of the Trident board: STATUS in task 3 shows drive 0 on line and ready") {
  const TridentMicroInstructionMemoryFake microcode(L_FROM_STATUS_AT_3);
  const ZeroConstantMemoryFake            constants;
  InputDevices                            devices;
  AudioDAC                                dac(&devices);
  XMMainMemory                            mainMemory(&dac);
  TridentPackFake                         pack(TridentGeometry::T80);
  AltoHardware                            alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  AltoHardwareActivity                    activity(&alto);
  activity.connectTrident();
  activity.loadTridentPack(0, &pack);
  alto.loadableRegisters().loadR(STARTF_FROM_R5, RUN_ENABLE_ON);
  alto.run(TRIDENT_START_CYCLES);
  CHECK(alto.processor().currentTask()                          == Task::TRIDENT_OUTPUT);
  CHECK((alto.processor().registers().l() & NOT_ON_LINE_OR_READY) == 0);
}

TEST_CASE("AltoHardwareActivity shows the Trident tasks always on an Alto with the Trident board, and on one without it only once they ran") {
  const NOPMicroInstructionMemoryFake microcode;
  const ZeroConstantMemoryFake        constants;
  InputDevices                        devices;
  AudioDAC                            dac(&devices);
  XMMainMemory                        mainMemory(&dac);
  AltoHardware                        withTrident(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  AltoHardware                        withoutTrident(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  AltoHardwareActivity                withTridentActivity(&withTrident);
  AltoHardwareActivity                withoutTridentActivity(&withoutTrident);
  withTridentActivity.connectTrident();
  CHECK(withTridentActivity.isShown(Task::TRIDENT_OUTPUT));
  CHECK(withTridentActivity.isShown(Task::TRIDENT_INPUT));
  CHECK_FALSE(withoutTridentActivity.isShown(Task::TRIDENT_OUTPUT));
  CHECK_FALSE(withoutTridentActivity.isShown(Task::TRIDENT_INPUT));
  withoutTrident.taskSpecificFunctions(Task::TRIDENT_INPUT)->executing();
  CHECK(withoutTridentActivity.isShown(Task::TRIDENT_INPUT));
}

TEST_CASE("AltoHardwareActivity loads a Trident pack through a counter, so the drive's lights show it loaded and reading while the controller reads a sector's header; a drive with no pack shows none") {
  const TridentReadMicroInstructionMemoryFake microcode;
  const ZeroConstantMemoryFake                constants;
  IOAreaFake                                  devices;
  XMMainMemory                                mainMemory(&devices);
  TridentPackFake                             pack(TridentGeometry::T80);
  AltoHardware                                alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  AltoHardwareActivity                        activity(&alto);
  activity.connectTrident();
  activity.loadTridentPack(0, &pack);
  alto.loadableRegisters().loadR(STARTF_FROM_R5, RUN_ENABLE_ON);
  alto.loadableRegisters().loadR(6, 010100);
  alto.loadableRegisters().loadR(7, 3);
  alto.loadableRegisters().loadR(010, 01000);
  alto.loadableRegisters().loadR(011, 01001);
  alto.run(500);
  CHECK(activity.tridentLights(0).isLoaded());
  CHECK(activity.tridentLights(0).isReading());
  CHECK_FALSE(activity.tridentLights(0).isWriting());
  CHECK_FALSE(activity.tridentLights(1).isLoaded());
  activity.startFrame();
  CHECK_FALSE(activity.tridentLights(0).isReading());
}
