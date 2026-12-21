#include "doctest.h"

#include "activity/ActivityJSON.hpp"
#include "activity/AltoHardwareActivity.hpp"
#include "audio/AudioDAC.hpp"
#include "cpu/NoDispatchPROM.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "disk/DiskUnit.hpp"
#include "fakes/DiskPackFake.hpp"
#include "fakes/NOPMicroInstructionMemoryFake.hpp"
#include "fakes/TridentPackFake.hpp"
#include "fakes/ZeroConstantMemoryFake.hpp"
#include "input/InputDevices.hpp"
#include "memory/XMMainMemory.hpp"
#include "microcode/Task.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoIIXMSystemType.hpp"
#include "trident/TridentGeometry.hpp"

#include <string>


static const AltoIIXMSystemType   ALTO_II_XM;
static const OneKRAMConfiguration ONE_K_RAM;
static const NoDispatchPROM       NO_DISPATCH_PROM;

static const bool RUNNING = false;
static const bool HALTED  = true;
static const int  CYCLES  = 1000;

static const std::string IDLE_TASKS = "{\"name\":\"KSEC\",\"title\":\"disk sector\",\"cycles\":0},"
                                      "{\"name\":\"ETHER\",\"title\":\"Ethernet\",\"cycles\":0},"
                                      "{\"name\":\"MRT\",\"title\":\"memory refresh\",\"cycles\":0},"
                                      "{\"name\":\"DWT\",\"title\":\"display word\",\"cycles\":0},"
                                      "{\"name\":\"CURT\",\"title\":\"cursor\",\"cycles\":0},"
                                      "{\"name\":\"DHT\",\"title\":\"display horizontal\",\"cycles\":0},"
                                      "{\"name\":\"DVT\",\"title\":\"display vertical\",\"cycles\":0},"
                                      "{\"name\":\"PART\",\"title\":\"parity\",\"cycles\":0},"
                                      "{\"name\":\"KWD\",\"title\":\"disk word\",\"cycles\":0}";

TEST_CASE("ActivityJSON writes one frame of activity as one JSON object for the page: halt, cycles, the named tasks in task order, the emulator's MPC and the Nova PC in octal, the drives and the DAC") {
  const NOPMicroInstructionMemoryFake microcode;
  const ZeroConstantMemoryFake        constants;
  InputDevices                        devices;
  AudioDAC                            dac(&devices);
  XMMainMemory                        mainMemory(&dac);
  AltoHardware                        alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  AltoHardwareActivity                activity(&alto);
  alto.run(CYCLES);
  CHECK(ActivityJSON::of(activity, RUNNING) ==
        "{\"halted\":false,\"cycles\":1000,"
        "\"tasks\":[{\"name\":\"emulator\",\"title\":\"emulator\",\"cycles\":1000}," + IDLE_TASKS + "],"
        "\"mpc\":\"0\",\"pc\":\"0\",\"pcMoving\":false,"
        "\"drives\":[{\"name\":\"DP0\",\"loaded\":false,\"read\":false,\"write\":false,\"seek\":false,\"cylinder\":-1,\"head\":-1,\"sector\":-1},"
        "{\"name\":\"DP1\",\"loaded\":false,\"read\":false,\"write\":false,\"seek\":false,\"cylinder\":-1,\"head\":-1,\"sector\":-1}],"
        "\"tridents\":[],"
        "\"dac\":0}");
}

TEST_CASE("ActivityJSON writes the halt, a moving Nova PC in octal and a loaded drive with the place of its heads") {
  const unsigned short                pc      = 0123456;
  const int                           novaPC  = 6;
  const NOPMicroInstructionMemoryFake microcode;
  const ZeroConstantMemoryFake        constants;
  InputDevices                        devices;
  AudioDAC                            dac(&devices);
  XMMainMemory                        mainMemory(&dac);
  DiskPackFake                        pack;
  AltoHardware                        alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  AltoHardwareActivity                activity(&alto);
  activity.loadPack(DiskUnit::DP1, &pack);
  alto.run(CYCLES);
  alto.loadableRegisters().loadR(novaPC, pc);
  const std::string json = ActivityJSON::of(activity, HALTED);
  CHECK(json.find("{\"halted\":true,") == 0);
  CHECK(json.find("\"pc\":\"123456\",\"pcMoving\":true") != std::string::npos);
  CHECK(json.find("{\"name\":\"DP1\",\"loaded\":true,\"read\":false,\"write\":false,\"seek\":false,\"cylinder\":0,") != std::string::npos);
}

TEST_CASE("ActivityJSON writes an unused task only when it ran, as microcode in the control RAM may give it work") {
  const NOPMicroInstructionMemoryFake microcode;
  const ZeroConstantMemoryFake        constants;
  InputDevices                        devices;
  AudioDAC                            dac(&devices);
  XMMainMemory                        mainMemory(&dac);
  AltoHardware                        alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  AltoHardwareActivity                activity(&alto);
  alto.run(CYCLES);
  CHECK(ActivityJSON::of(activity, RUNNING).find("unused") == std::string::npos);
  alto.taskSpecificFunctions(Task::UNUSED_6)->executing();
  CHECK(ActivityJSON::of(activity, RUNNING).find("{\"name\":\"KSEC\",\"title\":\"disk sector\",\"cycles\":0},{\"name\":\"unused\",\"title\":\"task 6\",\"cycles\":1},{\"name\":\"ETHER\"") != std::string::npos);
}

TEST_CASE("ActivityJSON writes the Trident tasks by name and title, in task order, on an Alto with the Trident board, even while they are idle") {
  const NOPMicroInstructionMemoryFake microcode;
  const ZeroConstantMemoryFake        constants;
  InputDevices                        devices;
  AudioDAC                            dac(&devices);
  XMMainMemory                        mainMemory(&dac);
  AltoHardware                        alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  AltoHardwareActivity                activity(&alto);
  activity.connectTrident();
  alto.run(CYCLES);
  const std::string json = ActivityJSON::of(activity, RUNNING);
  CHECK(json.find("{\"name\":\"TRIDENT OUT\",\"title\":\"Trident output\",\"cycles\":0},{\"name\":\"KSEC\"") != std::string::npos);
  CHECK(json.find("{\"name\":\"KWD\",\"title\":\"disk word\",\"cycles\":0},{\"name\":\"TRIDENT IN\",\"title\":\"Trident input\",\"cycles\":0}]") != std::string::npos);
}

TEST_CASE("ActivityJSON writes each Trident drive that holds a pack, by drive number, with its read and write lights, after the Diablo drives") {
  const NOPMicroInstructionMemoryFake microcode;
  const ZeroConstantMemoryFake        constants;
  InputDevices                        devices;
  AudioDAC                            dac(&devices);
  XMMainMemory                        mainMemory(&dac);
  TridentPackFake                     t80(TridentGeometry::T80);
  TridentPackFake                     t300(TridentGeometry::T300);
  AltoHardware                        alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS);
  AltoHardwareActivity                activity(&alto);
  activity.connectTrident();
  activity.loadTridentPack(0, &t80);
  activity.loadTridentPack(3, &t300);
  alto.run(CYCLES);
  CHECK(ActivityJSON::of(activity, RUNNING).find("\"tridents\":[{\"name\":\"Trident 0\",\"read\":false,\"write\":false},{\"name\":\"Trident 3\",\"read\":false,\"write\":false}],\"dac\":0}") != std::string::npos);
}
