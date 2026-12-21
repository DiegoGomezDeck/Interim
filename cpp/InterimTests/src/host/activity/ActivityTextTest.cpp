#include "doctest.h"

#include "activity/ActivityText.hpp"
#include "activity/AltoHardwareActivity.hpp"
#include "activity/DiabloLights.hpp"
#include "activity/DiskActivity.hpp"
#include "activity/TridentLights.hpp"
#include "audio/AudioDAC.hpp"
#include "cpu/NoDispatchPROM.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "fakes/AudioSinkSpy.hpp"
#include "fakes/NOPMicroInstructionMemoryFake.hpp"
#include "fakes/TridentPackFake.hpp"
#include "fakes/ZeroConstantMemoryFake.hpp"
#include "input/InputDevices.hpp"
#include "memory/XMMainMemory.hpp"
#include "microcode/Task.hpp"
#include "panels/InfoLine.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoIIXMSystemType.hpp"
#include "trident/TridentGeometry.hpp"

#include <ostream>
#include <string>
#include <vector>


static const AltoIIXMSystemType   ALTO_II_XM;
static const OneKRAMConfiguration ONE_K_RAM;
static const NoDispatchPROM       NO_DISPATCH_PROM;

static std::string shown(const MarkedRun& run) {
  if (!run.isLamp()) {
    return run.text();
  }
  return (run.isLit() ? "[lit " : "[unlit ") + run.text() + "]";
}

static std::ostream& operator<<(std::ostream& stream, const InfoLine& line) {
  stream << (int) line.style() << " \"";
  for (const MarkedRun& run : line.runs()) {
    stream << shown(run);
  }
  return stream << "\"";
}

static const bool RUNNING = false;
static const bool HALTED  = true;
static const bool LIT     = true;
static const bool UNLIT   = false;

static const std::string FIGURE_SPACE      = "\u2007";
static const std::string PUNCTUATION_SPACE = "\u2008";
static const std::string NO_CYCLES         = FIGURE_SPACE + FIGURE_SPACE + FIGURE_SPACE + PUNCTUATION_SPACE + FIGURE_SPACE + FIGURE_SPACE + "0";

struct ActivityTextAlto {
  const NOPMicroInstructionMemoryFake microcode;
  const ZeroConstantMemoryFake        constants;
  InputDevices                        devices;
  AudioDAC                            dac;
  XMMainMemory                        mainMemory;
  AltoHardware                        alto;
  AltoHardwareActivity                activity;

  ActivityTextAlto() :
    microcode(),
    constants(),
    devices(),
    dac(&devices),
    mainMemory(&dac),
    alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoHardware::DEFAULT_HOST_ADDRESS),
    activity(&alto)
  {
  }
};

static InfoLine plain(InfoStyle style, const std::string& text) {
  return InfoLine(style, { MarkedRun(text, false) });
}

static InfoLine pcsLine(const std::string& pcs, bool moving) {
  return InfoLine(InfoStyle::TEXT, { MarkedRun(pcs + " ", false), MarkedRun::lamp("moving", moving) });
}

static InfoLine driveLine(const std::string& name, bool reading, bool writing, bool seeking, const std::string& place) {
  return InfoLine(InfoStyle::TEXT, {
    MarkedRun(name + " ", false),
    MarkedRun::lamp("read", reading),
    MarkedRun(" ", false),
    MarkedRun::lamp("write", writing),
    MarkedRun(" ", false),
    MarkedRun::lamp("seek", seeking),
    MarkedRun(": " + place, false)
  });
}

static InfoLine tridentLine(const std::string& name, bool reading, bool writing) {
  return InfoLine(InfoStyle::TEXT, {
    MarkedRun(name + " ", false),
    MarkedRun::lamp("read", reading),
    MarkedRun(" ", false),
    MarkedRun::lamp("write", writing)
  });
}

static InfoLine firstTasksLineAfter(int cycles) {
  ActivityTextAlto alto;
  alto.alto.run(cycles);
  const std::vector<InfoLine> lines = ActivityText::of(alto.activity, RUNNING);
  REQUIRE(lines.size() >= 4);
  return lines[3];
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
  alto.alto.run(cycles);
  const std::vector<InfoLine> lines = ActivityText::of(alto.activity, RUNNING);
  REQUIRE(lines.size() >= 6);
  CHECK(lines[3] == plain(InfoStyle::TEXT, "emulator 1,234,567 · KSEC " + NO_CYCLES + " · ETHER " + NO_CYCLES + " · MRT " + NO_CYCLES));
  CHECK(lines[4] == plain(InfoStyle::TEXT, "DWT " + NO_CYCLES + " · CURT " + NO_CYCLES + " · DHT " + NO_CYCLES + " · DVT " + NO_CYCLES));
  CHECK(lines[5] == plain(InfoStyle::TEXT, "PART " + NO_CYCLES + " · KWD " + NO_CYCLES));
}

TEST_CASE("ActivityText keeps each task's cycles as wide as a full frame's 294,118, right aligned with figure spaces for digits and punctuation spaces for commas, so the next task does not shift") {
  const int fullFrameCycles = 294118;
  const int fewCycles       = 999;
  CHECK(firstTasksLineAfter(fullFrameCycles) == plain(InfoStyle::TEXT, "emulator 294,118 · KSEC " + NO_CYCLES + " · ETHER " + NO_CYCLES + " · MRT " + NO_CYCLES));
  CHECK(firstTasksLineAfter(fewCycles) == plain(InfoStyle::TEXT, "emulator " + FIGURE_SPACE + FIGURE_SPACE + FIGURE_SPACE + PUNCTUATION_SPACE + "999 · KSEC " + NO_CYCLES + " · ETHER " + NO_CYCLES + " · MRT " + NO_CYCLES));
}

TEST_CASE("ActivityText shows an unused task by its title only when it ran, as microcode in the control RAM may give it work") {
  const int        cycles = 1000;
  ActivityTextAlto alto;
  alto.alto.run(cycles);
  alto.alto.taskSpecificFunctions(Task::UNUSED_6)->executing();
  const std::vector<InfoLine> lines = ActivityText::of(alto.activity, RUNNING);
  REQUIRE(lines.size() >= 6);
  CHECK(lines[3] == plain(InfoStyle::TEXT, "emulator " + FIGURE_SPACE + FIGURE_SPACE + FIGURE_SPACE + PUNCTUATION_SPACE + "999 · KSEC " + NO_CYCLES + " · task 6 " + FIGURE_SPACE + FIGURE_SPACE + FIGURE_SPACE + PUNCTUATION_SPACE + FIGURE_SPACE + FIGURE_SPACE + "1 · ETHER " + NO_CYCLES));
  CHECK(lines[5] == plain(InfoStyle::TEXT, "DVT " + NO_CYCLES + " · PART " + NO_CYCLES + " · KWD " + NO_CYCLES));
}

TEST_CASE("ActivityText shows the emulator's MPC and the Nova PC in octal after the tasks, as wide as their largest, 1777 and 177777, and its moving lamp always, lit when the Nova PC moved in the frame") {
  const unsigned short pc     = 0123456;
  const int            novaPC = 6;
  ActivityTextAlto     alto;
  alto.alto.run(1);
  REQUIRE(ActivityText::of(alto.activity, RUNNING).size() >= 7);
  CHECK(ActivityText::of(alto.activity, RUNNING)[6] == pcsLine("Emulator MPC " + FIGURE_SPACE + FIGURE_SPACE + FIGURE_SPACE + "0 · Nova PC " + FIGURE_SPACE + FIGURE_SPACE + FIGURE_SPACE + FIGURE_SPACE + FIGURE_SPACE + "0", UNLIT));
  alto.alto.loadableRegisters().loadR(novaPC, pc);
  CHECK(ActivityText::of(alto.activity, RUNNING)[6] == pcsLine("Emulator MPC " + FIGURE_SPACE + FIGURE_SPACE + FIGURE_SPACE + "0 · Nova PC 123456", LIT));
}

TEST_CASE("ActivityText shows each drive after the PCs, its lights unlit and no pack while none is loaded") {
  ActivityTextAlto alto;
  const std::vector<InfoLine> lines = ActivityText::of(alto.activity, RUNNING);
  REQUIRE(lines.size() >= 9);
  CHECK(lines[7] == driveLine("DP0", UNLIT, UNLIT, UNLIT, "no pack"));
  CHECK(lines[8] == driveLine("DP1", UNLIT, UNLIT, UNLIT, "no pack"));
}

TEST_CASE("ActivityText shows a drive's three lights, read, write and seek, always in their place, lit or unlit, and where its heads are, as the web panel does, each number as wide as a Diablo 44's largest so the words after it do not shift") {
  const bool        loaded      = true;
  const int         kwdCycles   = 10;
  const int         noKWDCycles = 0;
  const int         cylinder    = 12;
  const int         head        = 1;
  const int         sector      = 3;
  const std::string place       = "cylinder " + FIGURE_SPACE + "12 · head 1 · sector " + FIGURE_SPACE + "3";
  DiskActivity      reading;
  reading.readWord(cylinder - 1, head, sector);
  reading.readWord(cylinder, head, sector);
  DiskActivity writing;
  writing.wroteWord(cylinder, head, sector);
  CHECK(ActivityText::drive("DP0", DiabloLights(loaded, DiskActivity(), noKWDCycles)) == driveLine("DP0", UNLIT, UNLIT, UNLIT, "loaded"));
  CHECK(ActivityText::drive("DP0", DiabloLights(loaded, reading, kwdCycles)) == driveLine("DP0", LIT, UNLIT, LIT, place));
  CHECK(ActivityText::drive("DP1", DiabloLights(loaded, writing, kwdCycles)) == driveLine("DP1", UNLIT, LIT, UNLIT, place));
  CHECK(ActivityText::drive("DP1", DiabloLights(loaded, reading, noKWDCycles)) == driveLine("DP1", UNLIT, UNLIT, LIT, place));
}

TEST_CASE("ActivityText shows each Trident drive that holds a pack after the Diablo drives, by drive number, with its read and write lights") {
  TridentPackFake  t80(TridentGeometry::T80);
  TridentPackFake  t300(TridentGeometry::T300);
  ActivityTextAlto alto;
  alto.activity.connectTrident();
  alto.activity.loadTridentPack(0, &t80);
  alto.activity.loadTridentPack(3, &t300);
  const std::vector<InfoLine> lines = ActivityText::of(alto.activity, RUNNING);
  REQUIRE(lines.size() >= 11);
  CHECK(lines[8] == driveLine("DP1", UNLIT, UNLIT, UNLIT, "no pack"));
  CHECK(lines[9] == tridentLine("Trident 0", UNLIT, UNLIT));
  CHECK(lines[10] == tridentLine("Trident 3", UNLIT, UNLIT));
}

TEST_CASE("ActivityText shows a Trident drive's read and write lights always in their place, lit or unlit") {
  const bool   loaded = true;
  DiskActivity reading;
  reading.readWord(0, 0, 0);
  DiskActivity writing;
  writing.wroteWord(0, 0, 0);
  CHECK(ActivityText::trident("Trident 0", TridentLights(loaded, DiskActivity())) == tridentLine("Trident 0", UNLIT, UNLIT));
  CHECK(ActivityText::trident("Trident 1", TridentLights(loaded, reading)) == tridentLine("Trident 1", LIT, UNLIT));
  CHECK(ActivityText::trident("Trident 7", TridentLights(loaded, writing)) == tridentLine("Trident 7", UNLIT, LIT));
}

TEST_CASE("ActivityText ends with the samples the DAC took in the frame, as wide as a full frame's cycles so the words after them do not shift") {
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
  CHECK(lines[9] == plain(InfoStyle::TEXT, "DAC " + FIGURE_SPACE + FIGURE_SPACE + "1,234 samples/frame"));
}
