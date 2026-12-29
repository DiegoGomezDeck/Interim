#include "doctest.h"

#include "activity/AltoHardwareActivity.hpp"
#include "activity/DiabloLights.hpp"
#include "audio/AudioDAC.hpp"
#include "cpu/BusSource.hpp"
#include "disk/DiskPack.hpp"
#include "disk/DiskRecord.hpp"
#include "disk/DiskUnit.hpp"
#include "disk/PackGeometry.hpp"
#include "fakes/AltoHardwareRig.hpp"
#include "fakes/AudioSinkSpy.hpp"
#include "fakes/DiskPackFake.hpp"
#include "fakes/MicroWords.hpp"
#include "fakes/NOPMicroInstructionMemoryFake.hpp"
#include "fakes/OrbitMicroInstructionMemoryFake.hpp"
#include "fakes/TridentMicroInstructionMemoryFake.hpp"
#include "fakes/TridentPackFake.hpp"
#include "fakes/TridentReadMicroInstructionMemoryFake.hpp"
#include "input/InputDevices.hpp"
#include "microcode/Task.hpp"
#include "system/AltoHardware.hpp"
#include "timing/AltoTiming.hpp"
#include "trident/TridentFunctions.hpp"

#include <vector>


static const int FIELD_CYCLES = (int) AltoTiming::FIELD_CYCLES;
static const int NOVA_PC      = 6;

static const unsigned int   L_FROM_STATUS_AT_3   = MicroWords::bs(BusSource::NONE) | MicroWords::f2(TridentFunctions::STATUS) | MicroWords::LOAD_L | MicroWords::next(3);
static const unsigned short RUN_ENABLE_ON        = 040;
static const int            STARTF_FROM_R5       = 5;
static const int            TRIDENT_START_CYCLES = 12;

TEST_CASE("AltoHardwareActivity counts every cycle of an Alto whose microcode only loops in the emulator as the emulator's, the frame's cycles minus the other tasks' counted ones") {
  const int                           cycles = 1000;
  const NOPMicroInstructionMemoryFake microcode;
  AltoHardwareRig                     rig(&microcode);
  AltoHardware                        alto   = rig.alto();
  AltoHardwareActivity                activity(&alto);
  alto.run(cycles);
  CHECK(activity.frameCycles() == cycles);
  CHECK(activity.taskCycles(Task::EMULATOR) == cycles);
  CHECK(activity.taskCycles(Task::KSEC) == 0);
  CHECK(activity.taskCycles(Task::DWT) == 0);
}

TEST_CASE("AltoHardwareActivity adds the cycles of the tasks of a group") {
  const NOPMicroInstructionMemoryFake microcode;
  AltoHardwareRig                     rig(&microcode);
  AltoHardware                        alto = rig.alto();
  AltoHardwareActivity                activity(&alto);
  alto.run(10);
  alto.taskSpecificFunctions(Task::KSEC)->executing();
  alto.taskSpecificFunctions(Task::KWD)->executing();
  alto.taskSpecificFunctions(Task::KWD)->executing();
  alto.taskSpecificFunctions(Task::ETHER)->executing();
  CHECK(activity.groupCycles("disk") == 3);
  CHECK(activity.groupCycles("Ethernet") == 1);
  CHECK(activity.groupCycles("emulator") == 6);
  CHECK(activity.groupCycles("display") == 0);
  CHECK(activity.groupPercent("disk") == 30);
  CHECK(activity.groupPercent("display") == 0);
}

TEST_CASE("AltoHardwareActivity starts counting again for each frame") {
  const int                           firstFrame  = 1000;
  const int                           secondFrame = 500;
  const NOPMicroInstructionMemoryFake microcode;
  AltoHardwareRig                     rig(&microcode);
  AltoHardware                        alto        = rig.alto();
  AltoHardwareActivity                activity(&alto);
  alto.run(firstFrame);
  activity.startFrame();
  alto.run(secondFrame);
  CHECK(activity.frameCycles() == secondFrame);
  CHECK(activity.taskCycles(Task::EMULATOR) == secondFrame);
}

TEST_CASE("AltoHardwareActivity shows the Nova PC, R6 of the emulator microcode ($PC in AltoCode24.mu, as ContrAlto 2's debugger reads it), and whether it moved since the frame started") {
  const unsigned short                pc   = 0123456;
  const NOPMicroInstructionMemoryFake microcode;
  AltoHardwareRig                     rig(&microcode);
  AltoHardware                        alto = rig.alto();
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
  AltoHardwareRig                     rig(&microcode);
  AltoHardware                        alto = rig.alto();
  AltoHardwareActivity                activity(&alto);
  alto.run(FIELD_CYCLES);
  CHECK(activity.emulatorMPC() == alto.processor().mpc(Task::EMULATOR));
}

TEST_CASE("AltoHardwareActivity counts the pack the Alto loads into a drive, so the drive's lights show it loaded and where its heads are; a drive with no pack shows none") {
  const NOPMicroInstructionMemoryFake microcode;
  DiskPackFake                        pack;
  AltoHardwareRig                     rig(&microcode);
  AltoHardware                        alto = rig.alto();
  AltoHardwareActivity                activity(&alto);
  alto.loadPack(DiskUnit::DP0, activity.counting(DiskUnit::DP0, &pack));
  alto.run(FIELD_CYCLES);
  CHECK(activity.lights(DiskUnit::DP0).isLoaded());
  CHECK(activity.lights(DiskUnit::DP0).cylinder() == 0);
  CHECK(!activity.lights(DiskUnit::DP0).isReading());
  CHECK(!activity.lights(DiskUnit::DP1).isLoaded());
}

TEST_CASE("AltoHardwareActivity keeps counting for a drive's pack once it counts for another, as the drive still commits a sector to the old pack when it loads the new one") {
  const unsigned short                word = 0123456;
  const NOPMicroInstructionMemoryFake microcode;
  DiskPackFake                        oldPack;
  DiskPackFake                        newPack;
  AltoHardwareRig                     rig(&microcode);
  AltoHardware                        alto     = rig.alto();
  AltoHardwareActivity                activity(&alto);
  DiskPack*                           counting = activity.counting(DiskUnit::DP0, &oldPack);
  activity.counting(DiskUnit::DP0, &newPack);
  counting->write(0, 0, 0, DiskRecord::DATA, 0, word);
  CHECK(oldPack.read(0, 0, 0, DiskRecord::DATA, 0) == word);
}

TEST_CASE("AltoHardwareActivity answers a counter for an AudioSink: connected to the DAC, its samples reach the sink stamped with the Alto's cycle and are counted for the frame") {
  const int                           dacAddress = 0177776;
  const unsigned short                sample     = 0100000;
  const int                           cycles     = 5;
  const NOPMicroInstructionMemoryFake microcode;
  InputDevices                        devices;
  AudioDAC                            dac(&devices);
  AudioSinkSpy                        sink;
  AltoHardwareRig                     rig(&microcode, &dac);
  AltoHardware                        alto       = rig.alto();
  AltoHardwareActivity                activity(&alto);
  dac.connect(activity.counting(&sink), alto.clock());
  alto.run(cycles);
  rig.mainMemory().write(dacAddress, sample);
  CHECK(sink.cycles() == std::vector<long long>({cycles}));
  CHECK(sink.samples() == std::vector<unsigned short>({sample}));
  CHECK(activity.dacSamples() == 1);
  activity.startFrame();
  CHECK(activity.dacSamples() == 0);
}

TEST_CASE("AltoHardwareActivity keeps counting for an AudioSink once it counts for another: the DAC still holds the old counter until the new one is connected") {
  const long long                     cycle    = 5;
  const unsigned short                sample   = 0100000;
  const NOPMicroInstructionMemoryFake microcode;
  AudioSinkSpy                        oldSink;
  AudioSinkSpy                        newSink;
  AltoHardwareRig                     rig(&microcode);
  AltoHardware                        alto     = rig.alto();
  AltoHardwareActivity                activity(&alto);
  AudioSink*                          counting = activity.counting(&oldSink);
  activity.counting(&newSink);
  counting->writeSample(cycle, sample);
  CHECK(oldSink.samples() == std::vector<unsigned short>({sample}));
  CHECK(activity.dacSamples() == 1);
}

TEST_CASE("AltoHardwareActivity counts the cycles of the tasks of the Trident board: the emulator's STARTF with AC0 40B wakes task 3, which runs and is counted") {
  const TridentMicroInstructionMemoryFake microcode(L_FROM_STATUS_AT_3);
  AltoHardwareRig                         rig(&microcode);
  AltoHardware                            alto = rig.altoWithTrident();
  AltoHardwareActivity                    activity(&alto);
  alto.loadableRegisters().loadR(STARTF_FROM_R5, RUN_ENABLE_ON);
  alto.run(TRIDENT_START_CYCLES);
  CHECK(alto.processor().currentTask() == Task::TRIDENT_OUTPUT);
  CHECK(activity.taskCycles(Task::TRIDENT_OUTPUT) > 0);
}

TEST_CASE("AltoHardwareActivity counts the cycles of the task of the Orbit board: the emulator's STARTF with AC0 4 wakes task 1, which runs and is counted") {
  const unsigned short                  printers = 4;
  const OrbitMicroInstructionMemoryFake microcode;
  AltoHardwareRig                       rig(&microcode);
  AltoHardware                          alto = rig.altoWithOrbit();
  AltoHardwareActivity                  activity(&alto);
  alto.loadableRegisters().loadR(STARTF_FROM_R5, printers);
  alto.run(TRIDENT_START_CYCLES);
  CHECK(alto.processor().currentTask() == Task::ORBIT);
  CHECK(activity.taskCycles(Task::ORBIT) > 0);
}

TEST_CASE("AltoHardwareActivity shows the Trident tasks always on an Alto with the Trident board") {
  const NOPMicroInstructionMemoryFake microcode;
  AltoHardwareRig                     rig(&microcode);
  AltoHardware                        alto = rig.altoWithTrident();
  AltoHardwareActivity                activity(&alto);
  CHECK(activity.isShown(Task::TRIDENT_OUTPUT));
  CHECK(activity.isShown(Task::TRIDENT_INPUT));
}

TEST_CASE("AltoHardwareActivity shows the Trident tasks on an Alto without the Trident board only once they ran") {
  const NOPMicroInstructionMemoryFake microcode;
  AltoHardwareRig                     rig(&microcode);
  AltoHardware                        alto = rig.alto();
  AltoHardwareActivity                activity(&alto);
  CHECK_FALSE(activity.isShown(Task::TRIDENT_OUTPUT));
  CHECK_FALSE(activity.isShown(Task::TRIDENT_INPUT));
  alto.taskSpecificFunctions(Task::TRIDENT_INPUT)->executing();
  CHECK(activity.isShown(Task::TRIDENT_INPUT));
}

TEST_CASE("AltoHardwareActivity shows the Orbit task always on an Alto with the Orbit board") {
  const NOPMicroInstructionMemoryFake microcode;
  AltoHardwareRig                     rig(&microcode);
  AltoHardware                        alto = rig.altoWithOrbit();
  AltoHardwareActivity                activity(&alto);
  CHECK(activity.isShown(Task::ORBIT));
}

TEST_CASE("AltoHardwareActivity shows the Orbit task on an Alto without the Orbit board only once it ran") {
  const NOPMicroInstructionMemoryFake microcode;
  AltoHardwareRig                     rig(&microcode);
  AltoHardware                        alto = rig.alto();
  AltoHardwareActivity                activity(&alto);
  CHECK_FALSE(activity.isShown(Task::ORBIT));
  alto.taskSpecificFunctions(Task::ORBIT)->executing();
  CHECK(activity.isShown(Task::ORBIT));
}

TEST_CASE("AltoHardwareActivity counts the pack the Alto loads into a Trident drive, so the drive's lights show it loaded and reading while the controller reads a sector's header; a drive with no pack shows none") {
  const TridentReadMicroInstructionMemoryFake microcode;
  TridentPackFake                             pack(PackGeometry::T80);
  AltoHardwareRig                             rig(&microcode);
  AltoHardware                                alto = rig.altoWithTrident();
  AltoHardwareActivity                        activity(&alto);
  alto.loadTridentPack(0, activity.countingTrident(0, &pack));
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

TEST_CASE("AltoHardwareActivity gives the same lights of each drive every time, so asking for them in each frame makes nothing new") {
  const NOPMicroInstructionMemoryFake microcode;
  AltoHardwareRig                     rig(&microcode);
  AltoHardware                        alto = rig.alto();
  const AltoHardwareActivity          activity(&alto);
  CHECK(&activity.lights(DiskUnit::DP0) == &activity.lights(DiskUnit::DP0));
  CHECK(&activity.lights(DiskUnit::DP0) != &activity.lights(DiskUnit::DP1));
  CHECK(&activity.tridentLights(0) == &activity.tridentLights(0));
  CHECK(&activity.tridentLights(0) != &activity.tridentLights(1));
}
