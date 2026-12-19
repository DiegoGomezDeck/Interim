#include "doctest.h"

#include "ActivityText.hpp"
#include "AltoIIActivity.hpp"
#include "AltoIIRunner.hpp"
#include "DiabloLights.hpp"
#include "InfoLine.hpp"
#include "activity/DiskActivity.hpp"
#include "audio/AudioDAC.hpp"
#include "cpu/NoDispatchPROM.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "fakes/AudioSinkSpy.hpp"
#include "fakes/NOPMicroInstructionMemoryFake.hpp"
#include "fakes/ZeroConstantMemoryFake.hpp"
#include "input/InputDevices.hpp"
#include "memory/XMMainMemory.hpp"
#include "microcode/Task.hpp"
#include "system/AltoII.hpp"
#include "system/AltoIIXMSystemType.hpp"

#include <ostream>
#include <string>
#include <vector>


static const AltoIIXMSystemType   ALTO_II_XM;
static const OneKRAMConfiguration ONE_K_RAM;
static const NoDispatchPROM       NO_DISPATCH_PROM;

static std::ostream& operator<<(std::ostream& stream, const InfoLine& line) {
  return stream << (int) line.style() << " \"" << line.text() << "\"";
}

static const bool RUNNING = false;
static const bool HALTED  = true;

struct ActivityTextAlto {
  const NOPMicroInstructionMemoryFake microcode;
  const ZeroConstantMemoryFake        constants;
  InputDevices                        devices;
  AudioDAC                            dac;
  XMMainMemory                        mainMemory;
  AltoII                              alto;
  AltoIIRunner                        runner;
  AltoIIActivity                      activity;

  ActivityTextAlto() :
    microcode(),
    constants(),
    devices(),
    dac(&devices),
    mainMemory(&dac),
    alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoII::DEFAULT_HOST_ADDRESS),
    runner(&alto),
    activity(&alto, &runner)
  {
  }
};

static InfoLine plain(InfoStyle style, const std::string& text) {
  return InfoLine(style, { MarkedRun(text, false) });
}

TEST_CASE("ActivityText heads the frame's activity as the web panel does, an emulator aid, and tells whether the Alto runs or halted") {
  ActivityTextAlto alto;
  const std::vector<InfoLine> running = ActivityText::of(alto.activity, RUNNING);
  const std::vector<InfoLine> halted  = ActivityText::of(alto.activity, HALTED);
  REQUIRE(running.size() >= 3);
  REQUIRE(halted.size() >= 3);
  CHECK(running[0] == plain(InfoStyle::HEADING, "Hardware activity, per frame"));
  CHECK(running[1] == plain(InfoStyle::DETAILS, "Emulator aid: a real Alto has no such lamps"));
  CHECK(running[2] == plain(InfoStyle::TEXT, "Running"));
  CHECK(halted[2] == plain(InfoStyle::TEXT, "Halted"));
}

TEST_CASE("ActivityText shows the cycles each named task ran in the frame, four tasks a line in task order, with their digits grouped as the web panel groups them") {
  const int        cycles = 1234567;
  ActivityTextAlto alto;
  alto.runner.run(cycles);
  const std::vector<InfoLine> lines = ActivityText::of(alto.activity, RUNNING);
  REQUIRE(lines.size() >= 6);
  CHECK(lines[3] == plain(InfoStyle::TEXT, "emulator 1,234,567 · KSEC 0 · ETHER 0 · MRT 0"));
  CHECK(lines[4] == plain(InfoStyle::TEXT, "DWT 0 · CURT 0 · DHT 0 · DVT 0"));
  CHECK(lines[5] == plain(InfoStyle::TEXT, "PART 0 · KWD 0"));
}

TEST_CASE("ActivityText shows an unused task by its title only when it ran, as microcode in the control RAM may give it work") {
  const int        cycles = 1000;
  ActivityTextAlto alto;
  alto.runner.run(cycles);
  alto.alto.taskSpecificFunctions(Task::UNUSED_17)->executing();
  const std::vector<InfoLine> lines = ActivityText::of(alto.activity, RUNNING);
  REQUIRE(lines.size() >= 6);
  CHECK(lines[3] == plain(InfoStyle::TEXT, "emulator 999 · KSEC 0 · ETHER 0 · MRT 0"));
  CHECK(lines[5] == plain(InfoStyle::TEXT, "PART 0 · KWD 0 · task 17 1"));
}

TEST_CASE("ActivityText shows the emulator's MPC and the Nova PC in octal after the tasks, and whether the Nova PC moved in the frame") {
  const unsigned short pc     = 0123456;
  const int            novaPC = 6;
  ActivityTextAlto     alto;
  alto.runner.run(1);
  REQUIRE(ActivityText::of(alto.activity, RUNNING).size() >= 7);
  CHECK(ActivityText::of(alto.activity, RUNNING)[6] == plain(InfoStyle::TEXT, "Emulator MPC 0 · Nova PC 0"));
  alto.alto.loadableRegisters().loadR(novaPC, pc);
  CHECK(ActivityText::of(alto.activity, RUNNING)[6] == plain(InfoStyle::TEXT, "Emulator MPC 0 · Nova PC 123456 moving"));
}

TEST_CASE("ActivityText shows each drive after the PCs, with no pack while none is loaded") {
  ActivityTextAlto alto;
  const std::vector<InfoLine> lines = ActivityText::of(alto.activity, RUNNING);
  REQUIRE(lines.size() >= 9);
  CHECK(lines[7] == plain(InfoStyle::TEXT, "DP0: no pack"));
  CHECK(lines[8] == plain(InfoStyle::TEXT, "DP1: no pack"));
}

TEST_CASE("ActivityText shows a drive's lit lights, read, write and seek, and where its heads are, as the web panel does") {
  const bool   loaded       = true;
  const int    kwdCycles    = 10;
  const int    noKWDCycles  = 0;
  const int    cylinder     = 12;
  const int    head         = 1;
  const int    sector       = 3;
  DiskActivity reading;
  reading.readWord(cylinder - 1, head, sector);
  reading.readWord(cylinder, head, sector);
  DiskActivity writing;
  writing.wroteWord(cylinder, head, sector);
  CHECK(ActivityText::drive("DP0", DiabloLights(loaded, DiskActivity(), noKWDCycles)) == "DP0: loaded");
  CHECK(ActivityText::drive("DP0", DiabloLights(loaded, reading, kwdCycles)) == "DP0 read seek: cylinder 12 · head 1 · sector 3");
  CHECK(ActivityText::drive("DP1", DiabloLights(loaded, writing, kwdCycles)) == "DP1 write: cylinder 12 · head 1 · sector 3");
  CHECK(ActivityText::drive("DP1", DiabloLights(loaded, reading, noKWDCycles)) == "DP1 seek: cylinder 12 · head 1 · sector 3");
}

TEST_CASE("ActivityText ends with the samples the DAC took in the frame, as the web panel does") {
  const int        dacAddress = 0177776;
  const int        samples    = 1234;
  AudioSinkSpy     sink;
  ActivityTextAlto alto;
  alto.activity.connectAudioSink(&alto.dac, &sink);
  for (int sample = 0; sample < samples; sample++) {
    alto.mainMemory.write(dacAddress, (unsigned short) sample);
  }
  const std::vector<InfoLine> lines = ActivityText::of(alto.activity, RUNNING);
  REQUIRE(lines.size() == 10);
  CHECK(lines[9] == plain(InfoStyle::TEXT, "DAC 1,234 samples/frame"));
}
