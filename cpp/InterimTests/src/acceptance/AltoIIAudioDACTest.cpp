#include "doctest.h"

#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/AltoSystemRig.hpp"
#include "disk/DiskUnit.hpp"
#include "fakes/AudioSinkSpy.hpp"
#include "fakes/TridentBoard.hpp"
#include "files/DiskPackFile.hpp"
#include "memory/MainMemory.hpp"
#include "microcode/Task.hpp"
#include "progress/CycleProgress.hpp"
#include "progress/SteadyClock.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoIIXMSystem.hpp"
#include "words/Word16.hpp"

#include <algorithm>
#include <functional>
#include <iostream>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const AltoIIXMSystem ALTO_II_XM;

static const bool           WITHOUT_XMSMALL   = !AltoIIPROMs::present() || !AltoIIDisks::present("xmsmall.dsk");
static const int            PC                = 6;
static const int            SAWTOOTH          = 0170000;
static const int            SAWTOOTH_WORDS    = 013;
static const unsigned short STEP              = 01001;
static const unsigned short SAMPLES           = 02000;
static const unsigned short DAC               = 0177776;
static const int            SAMPLES_LEFT      = SAWTOOTH + 012;
static const int            TRY_CYCLES        = 2000;
static const int            TRIES             = 100;

static const unsigned short LDA_1_STEP       = 024410;
static const unsigned short SUB_0_0          = 0102400;
static const unsigned short ADD_1_0          = 0123000;
static const unsigned short STA_0_AT_DAC     = 042406;
static const unsigned short DSZ_SAMPLES_LEFT = 014406;
static const unsigned short JMP_ADD_1_0      = 0775;
static const unsigned short JMP_ITSELF       = 0400;
static const unsigned short UNUSED           = 0;

static const unsigned short SAWTOOTH_PROGRAM[SAWTOOTH_WORDS] = {
  LDA_1_STEP,
  SUB_0_0,
  ADD_1_0,
  STA_0_AT_DAC,
  DSZ_SAMPLES_LEFT,
  JMP_ADD_1_0,
  JMP_ITSELF,
  UNUSED,
  STEP,
  DAC,
  SAMPLES
};

static std::vector<unsigned short> sawtooth() {
  std::vector<unsigned short> samples;
  unsigned short              sample = 0;
  for (int count = 0; count < SAMPLES; count++) {
    sample = Word16::fromInt(sample + STEP);
    samples.push_back(sample);
  }
  return samples;
}

static void run(AltoHardware& alto, CycleProgress& progress, int cycles) {
  for (int cycle = 0; cycle < cycles; cycle++) {
    alto.cycle();
    progress.cycled();
  }
}

static void startSawtooth(AltoHardware& alto, CycleProgress& progress, const AudioSinkSpy& sink) {
  for (int attempt = 0; attempt < TRIES && sink.cycles().empty(); attempt++) {
    alto.loadableRegisters().loadR(PC, SAWTOOTH);
    run(alto, progress, TRY_CYCLES);
  }
}

static void storeSawtooth(MainMemory* memory) {
  for (int word = 0; word < SAWTOOTH_WORDS; word++) {
    memory->write(SAWTOOTH + word, SAWTOOTH_PROGRAM[word], Task::EMULATOR, false);
  }
}

TEST_CASE("Alto II stores a Nova sawtooth to the Digital-Analog Converter at 177776B once xmsmall.dsk has booted and the emulator takes the program's address into PC: within 1000000 microcycles the AudioSink hears the program's 1024 samples in the order it stores them, each stamped with a cycle later than the one before, from the cycle the program starts, and the program counts its samples down to 0" * doctest::skip(WITHOUT_XMSMALL)) {
  const int     bootCycles  = 65000000;
  const int     soundCycles = 1000000;
  const int     totalCycles = bootCycles + soundCycles;
  DiskPackFile  pack(AltoIIDisks::path("xmsmall.dsk"));
  AudioSinkSpy  sink;
  AltoSystemRig rig(&ALTO_II_XM, TridentBoard::NONE);
  AltoHardware& alto        = *rig.machine();
  SteadyClock   clock;
  CycleProgress progress(std::cout, clock, totalCycles, CycleProgress::TEN_MILLION);
  alto.loadPack(DiskUnit::DP0, &pack);
  rig.dac()->connect(&sink, alto.clock());
  run(alto, progress, bootCycles);
  storeSawtooth(rig.mainMemory());
  startSawtooth(alto, progress, sink);
  run(alto, progress, soundCycles);
  CHECK(sink.samples() == sawtooth());
  REQUIRE(sink.cycles().size() == SAMPLES);
  CHECK(sink.cycles().front() >= bootCycles);
  CHECK(std::adjacent_find(sink.cycles().begin(), sink.cycles().end(), std::greater_equal<long long>()) == sink.cycles().end());
  CHECK(rig.mainMemory()->read(SAMPLES_LEFT, Task::EMULATOR, false) == 0);
}

TEST_SUITE_END();
