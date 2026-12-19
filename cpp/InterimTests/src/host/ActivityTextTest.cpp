#include "doctest.h"

#include "ActivityText.hpp"
#include "AltoIIActivity.hpp"
#include "AltoIIRunner.hpp"
#include "InfoLine.hpp"
#include "audio/AudioDAC.hpp"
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
