#include "doctest.h"

#include "ActivityText.hpp"
#include "AltoIIActivity.hpp"
#include "AltoIIRunner.hpp"
#include "InfoLine.hpp"
#include "audio/AudioDAC.hpp"
#include "cpu/Task.hpp"
#include "fakes/NOPMicroInstructionMemoryFake.hpp"
#include "fakes/ZeroConstantMemoryFake.hpp"
#include "input/InputDevices.hpp"
#include "memory/XMMainMemory.hpp"
#include "system/AltoII.hpp"

#include <ostream>
#include <string>
#include <vector>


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
    alto(&microcode, &constants, &mainMemory, AltoII::DEFAULT_HOST_ADDRESS),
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
