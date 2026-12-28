#include "doctest.h"

#include "activity/ActivityJSON.hpp"
#include "activity/AltoHardwareActivity.hpp"
#include "disk/DiskUnit.hpp"
#include "disk/PackGeometry.hpp"
#include "fakes/AltoHardwareRig.hpp"
#include "fakes/DiskPackFake.hpp"
#include "fakes/NOPMicroInstructionMemoryFake.hpp"
#include "fakes/TridentPackFake.hpp"
#include "microcode/Task.hpp"
#include "system/AltoHardware.hpp"

#include <string>


static const bool RUNNING = false;
static const bool HALTED  = true;
static const int  CYCLES  = 1000;

static const std::string IDLE_TASKS = "{\"name\":\"KSEC\",\"title\":\"disk sector\",\"group\":\"disk\",\"cycles\":\"0\"},"
                                      "{\"name\":\"ETHER\",\"title\":\"Ethernet\",\"group\":\"Ethernet\",\"cycles\":\"0\"},"
                                      "{\"name\":\"MRT\",\"title\":\"memory refresh\",\"group\":\"memory refresh\",\"cycles\":\"0\"},"
                                      "{\"name\":\"DWT\",\"title\":\"display word\",\"group\":\"display\",\"cycles\":\"0\"},"
                                      "{\"name\":\"CURT\",\"title\":\"cursor\",\"group\":\"display\",\"cycles\":\"0\"},"
                                      "{\"name\":\"DHT\",\"title\":\"display horizontal\",\"group\":\"display\",\"cycles\":\"0\"},"
                                      "{\"name\":\"DVT\",\"title\":\"display vertical\",\"group\":\"display\",\"cycles\":\"0\"},"
                                      "{\"name\":\"PART\",\"title\":\"parity\",\"group\":\"other\",\"cycles\":\"0\"},"
                                      "{\"name\":\"KWD\",\"title\":\"disk word\",\"group\":\"disk\",\"cycles\":\"0\"}";

TEST_CASE("ActivityJSON writes one frame of activity as one JSON object for the page: halt, the groups of tasks with their share of the frame and their cycles, the named tasks in task order, each with its group, the emulator's MPC and the Nova PC in octal, the drives and the DAC") {
  const NOPMicroInstructionMemoryFake microcode;
  AltoHardwareRig                     rig(&microcode);
  AltoHardware                        alto = rig.alto();
  AltoHardwareActivity                activity(&alto);
  alto.run(CYCLES);
  CHECK(ActivityJSON::of(activity, RUNNING) ==
        "{\"halted\":false,"
        "\"groups\":[{\"name\":\"emulator\",\"percent\":100,\"cycles\":\"1,000\"},{\"name\":\"display\",\"percent\":0,\"cycles\":\"0\"},{\"name\":\"memory refresh\",\"percent\":0,\"cycles\":\"0\"},"
        "{\"name\":\"disk\",\"percent\":0,\"cycles\":\"0\"},{\"name\":\"Ethernet\",\"percent\":0,\"cycles\":\"0\"},{\"name\":\"other\",\"percent\":0,\"cycles\":\"0\"}],"
        "\"tasks\":[{\"name\":\"emulator\",\"title\":\"emulator\",\"group\":\"emulator\",\"cycles\":\"1,000\"}," + IDLE_TASKS + "],"
        "\"mpc\":\"0\",\"pc\":\"0\",\"pcMoving\":false,"
        "\"drives\":[{\"name\":\"DP0\",\"read\":false,\"write\":false,\"seek\":false,\"place\":[\"no pack\"]},"
        "{\"name\":\"DP1\",\"read\":false,\"write\":false,\"seek\":false,\"place\":[\"no pack\"]}],"
        "\"tridents\":[],"
        "\"dac\":\"0\"}");
}

TEST_CASE("ActivityJSON writes the halt, a moving Nova PC in octal and a loaded drive with the place of its heads") {
  const unsigned short                pc     = 0123456;
  const int                           novaPC = 6;
  const NOPMicroInstructionMemoryFake microcode;
  DiskPackFake                        pack;
  AltoHardwareRig                     rig(&microcode);
  AltoHardware                        alto   = rig.alto();
  AltoHardwareActivity                activity(&alto);
  alto.loadPack(DiskUnit::DP1, activity.counting(DiskUnit::DP1, &pack));
  alto.run(CYCLES);
  alto.loadableRegisters().loadR(novaPC, pc);
  const std::string json = ActivityJSON::of(activity, HALTED);
  CHECK(json.find("{\"halted\":true,") == 0);
  CHECK(json.find("\"pc\":\"123456\",\"pcMoving\":true") != std::string::npos);
  CHECK(json.find("{\"name\":\"DP1\",\"read\":false,\"write\":false,\"seek\":false,\"place\":[\"cylinder \u2007\u20070\",\"head 0\",\"sector ") != std::string::npos);
}

TEST_CASE("ActivityJSON writes an unused task only when it ran, as microcode in the control RAM may give it work") {
  const NOPMicroInstructionMemoryFake microcode;
  AltoHardwareRig                     rig(&microcode);
  AltoHardware                        alto = rig.alto();
  AltoHardwareActivity                activity(&alto);
  alto.run(CYCLES);
  CHECK(ActivityJSON::of(activity, RUNNING).find("task 6") == std::string::npos);
  alto.taskSpecificFunctions(Task::UNUSED_6)->executing();
  CHECK(ActivityJSON::of(activity, RUNNING).find("{\"name\":\"KSEC\",\"title\":\"disk sector\",\"group\":\"disk\",\"cycles\":\"0\"},{\"name\":\"task 6\",\"title\":\"task 6\",\"group\":\"other\",\"cycles\":\"1\"},{\"name\":\"ETHER\"") != std::string::npos);
}

TEST_CASE("ActivityJSON writes the Trident tasks by name and title, in task order, on an Alto with the Trident board, even while they are idle") {
  const NOPMicroInstructionMemoryFake microcode;
  AltoHardwareRig                     rig(&microcode);
  AltoHardware                        alto = rig.altoWithTrident();
  AltoHardwareActivity                activity(&alto);
  alto.run(CYCLES);
  const std::string json = ActivityJSON::of(activity, RUNNING);
  CHECK(json.find("{\"name\":\"TRIDENT OUT\",\"title\":\"Trident output\",\"group\":\"disk\",\"cycles\":\"0\"},{\"name\":\"KSEC\"") != std::string::npos);
  CHECK(json.find("{\"name\":\"KWD\",\"title\":\"disk word\",\"group\":\"disk\",\"cycles\":\"0\"},{\"name\":\"TRIDENT IN\",\"title\":\"Trident input\",\"group\":\"disk\",\"cycles\":\"0\"}]") != std::string::npos);
}

TEST_CASE("ActivityJSON writes the Orbit task by name and title, after the emulator, on an Alto with the Orbit board, even while it is idle") {
  const NOPMicroInstructionMemoryFake microcode;
  AltoHardwareRig                     rig(&microcode);
  AltoHardware                        alto = rig.altoWithOrbit();
  AltoHardwareActivity                activity(&alto);
  alto.run(CYCLES);
  CHECK(ActivityJSON::of(activity, RUNNING).find(",{\"name\":\"ORBIT\",\"title\":\"Orbit\",\"group\":\"other\",\"cycles\":\"0\"},{\"name\":\"KSEC\"") != std::string::npos);
}

TEST_CASE("ActivityJSON writes each Trident drive that holds a pack, by drive number, with its read and write lights, after the Diablo drives") {
  const NOPMicroInstructionMemoryFake microcode;
  TridentPackFake                     t80(PackGeometry::T80);
  TridentPackFake                     t300(PackGeometry::T300);
  AltoHardwareRig                     rig(&microcode);
  AltoHardware                        alto = rig.altoWithTrident();
  AltoHardwareActivity                activity(&alto);
  alto.loadTridentPack(0, activity.countingTrident(0, &t80));
  alto.loadTridentPack(3, activity.countingTrident(3, &t300));
  alto.run(CYCLES);
  CHECK(ActivityJSON::of(activity, RUNNING).find("\"tridents\":[{\"name\":\"Trident 0\",\"read\":false,\"write\":false},{\"name\":\"Trident 3\",\"read\":false,\"write\":false}],\"dac\":\"0\"}") != std::string::npos);
}
