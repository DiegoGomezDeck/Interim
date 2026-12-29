#include "doctest.h"

#include "activity/ActivityReport.hpp"
#include "activity/AltoHardwareActivity.hpp"
#include "activity/DiskActivity.hpp"
#include "activity/TridentLights.hpp"
#include "audio/AudioDAC.hpp"
#include "disk/PackGeometry.hpp"
#include "fakes/AltoHardwareRig.hpp"
#include "fakes/AudioSinkSpy.hpp"
#include "fakes/DiabloLightsRig.hpp"
#include "fakes/NOPMicroInstructionMemoryFake.hpp"
#include "fakes/TridentPackFake.hpp"
#include "input/InputDevices.hpp"
#include "microcode/Task.hpp"
#include "system/AltoBoards.hpp"
#include "system/AltoHardware.hpp"

#include <algorithm>
#include <string>
#include <vector>


static const bool LIT   = true;
static const bool UNLIT = false;

struct ActivityReportAlto {
  const NOPMicroInstructionMemoryFake microcode;
  InputDevices                        devices;
  AudioDAC                            dac;
  AltoHardwareRig                     rig;
  AltoHardware                        alto;
  AltoHardwareActivity                activity;

  ActivityReportAlto() :
    ActivityReportAlto(AltoBoards::none())
  {
  }

  explicit ActivityReportAlto(const AltoBoards& boards) :
    microcode(),
    devices(),
    dac(&devices),
    rig(&microcode, &dac),
    alto(rig.altoWith(boards)),
    activity(&alto)
  {
  }
};

static ActivityDrive diablo(const std::string& name, bool reading, bool writing, bool seeking, const std::string& place) {
  return ActivityDrive(name, { MarkedRun::lamp("read", reading), MarkedRun::lamp("write", writing), MarkedRun::lamp("seek", seeking) }, place);
}

static ActivityDrive trident(const std::string& name, bool reading, bool writing) {
  return ActivityDrive(name, { MarkedRun::lamp("read", reading), MarkedRun::lamp("write", writing) }, "");
}

static bool has(const std::vector<ActivityDetail>& details, const ActivityDetail& detail) {
  return std::find(details.begin(), details.end(), detail) != details.end();
}

TEST_CASE("ActivityReport gives the share of the frame of each group of tasks, always all six in the same place") {
  ActivityReportAlto alto;
  alto.alto.run(750);
  for (int cycle = 0; cycle < 150; cycle++) {
    alto.alto.taskSpecificFunctions(Task::DWT)->executing();
    alto.alto.taskSpecificFunctions(Task::KSEC)->executing();
    alto.alto.taskSpecificFunctions(Task::KWD)->executing();
  }
  CHECK(ActivityReport(alto.activity).groups() == std::vector<ActivityGroup>({ { "emulator", 40 }, { "display", 20 }, { "memory refresh", 0 }, { "disk", 40 }, { "Ethernet", 0 }, { "other", 0 } }));
}

TEST_CASE("ActivityReport gives no share before the first cycle of a frame") {
  ActivityReportAlto alto;
  CHECK(ActivityReport(alto.activity).groups().front() == ActivityGroup("emulator", 0));
}

TEST_CASE("ActivityReport shows the lamps of both Diablo drives, unlit and with no pack while none is loaded") {
  ActivityReportAlto alto;
  CHECK(ActivityReport(alto.activity).drives() == std::vector<ActivityDrive>({ diablo("DP0", UNLIT, UNLIT, UNLIT, "no pack"), diablo("DP1", UNLIT, UNLIT, UNLIT, "no pack") }));
}

TEST_CASE("ActivityReport lights the lamps of a drive that reads, writes or seeks and says the cylinder its heads are on") {
  const std::string place = "cylinder \u2007" "12";
  DiabloLightsRig   idle;
  DiabloLightsRig   reading;
  DiabloLightsRig   writing;
  idle.lights.load();
  reading.lights.load();
  writing.lights.load();
  reading.disk.readWord(11, 1, 3);
  reading.disk.readWord(12, 1, 3);
  reading.runDiskWordTask();
  writing.disk.wroteWord(12, 1, 3);
  writing.runDiskWordTask();
  CHECK(ActivityReport::diablo("DP0", idle.lights) == diablo("DP0", UNLIT, UNLIT, UNLIT, "loaded"));
  CHECK(ActivityReport::diablo("DP0", reading.lights) == diablo("DP0", LIT, UNLIT, LIT, place));
  CHECK(ActivityReport::diablo("DP1", writing.lights) == diablo("DP1", UNLIT, LIT, UNLIT, place));
}

TEST_CASE("ActivityReport shows each Trident drive that holds a pack after the Diablo drives, with its two lamps") {
  TridentPackFake    t80(PackGeometry::T80);
  ActivityReportAlto alto(AltoBoards::withTrident());
  DiskActivity       reading;
  reading.readWord(0, 0, 0);
  alto.alto.loadTridentPack(3, alto.activity.countingTrident(3, &t80));
  const std::vector<ActivityDrive> drives = ActivityReport(alto.activity).drives();
  REQUIRE(drives.size() == 3);
  CHECK(drives[2] == trident("Trident 3", UNLIT, UNLIT));
  CHECK(ActivityReport::trident("Trident 1", TridentLights(&reading)) == trident("Trident 1", LIT, UNLIT));
}

TEST_CASE("ActivityReport details the cycles of each named task, their thousands apart, and of an unused one only when it ran") {
  ActivityReportAlto alto;
  alto.alto.run(1234007);
  CHECK(ActivityReport(alto.activity).details().front() == ActivityDetail("emulator", "1,234,007"));
  CHECK(has(ActivityReport(alto.activity).details(), ActivityDetail("KWD", "0")));
  CHECK_FALSE(has(ActivityReport(alto.activity).details(), ActivityDetail("task 6", "0")));
  alto.alto.taskSpecificFunctions(Task::UNUSED_6)->executing();
  CHECK(has(ActivityReport(alto.activity).details(), ActivityDetail("task 6", "1")));
}

TEST_CASE("ActivityReport details the MPC of the emulator and the Nova PC in octal, and the samples of the DAC") {
  const int          dacAddress = 0177776;
  const int          novaPC     = 6;
  AudioSinkSpy       sink;
  ActivityReportAlto alto;
  alto.dac.connect(alto.activity.counting(&sink), alto.alto.clock());
  alto.alto.loadableRegisters().loadR(novaPC, (unsigned short) 0123456);
  alto.rig.mainMemory().write(dacAddress, (unsigned short) 1);
  const std::vector<ActivityDetail> details = ActivityReport(alto.activity).details();
  CHECK(has(details, ActivityDetail("Emulator MPC", "0")));
  CHECK(has(details, ActivityDetail("Nova PC", "123456")));
  CHECK(details.back() == ActivityDetail("DAC samples", "1"));
}

TEST_CASE("ActivityReport tells the cycles of the Ethernet") {
  ActivityReportAlto alto;
  CHECK(ActivityReport(alto.activity).ether() == "0 cycles");
}

TEST_CASE("ActivityReport of a frame like the one before is equal to it, so a host has nothing to paint") {
  ActivityReportAlto alto;
  const ActivityReport before(alto.activity);
  CHECK(ActivityReport(alto.activity) == before);
  alto.alto.run(1);
  CHECK_FALSE(ActivityReport(alto.activity) == before);
}
