#include "doctest.h"

#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/NewDispatchPROMFile.hpp"
#include "audio/AudioDAC.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "cpu/Processor.hpp"
#include "disk/DiskUnit.hpp"
#include "fakes/AudioSinkSpy.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"
#include "hashing/FNV1a.hpp"
#include "input/InputDevices.hpp"
#include "memory/XMMainMemory.hpp"
#include "progress/CycleProgress.hpp"
#include "progress/SteadyClock.hpp"
#include "system/AltoII.hpp"
#include "words/Word16.hpp"

#include <iostream>
#include <vector>


static const bool           WITHOUT_XMSMALL   = !AltoIIPROMs::present() || !AltoIIDisks::present("xmsmall.dsk");
static const int            R_COUNT           = 32;
static const int            TRUE_MEMORY_WORDS = 0177000;
static const int            PC                = 6;
static const int            SAWTOOTH          = 0170000;
static const int            SAWTOOTH_WORDS    = 013;
static const unsigned short STEP              = 01001;
static const unsigned short SAMPLES           = 02000;
static const unsigned short DAC               = 0177776;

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

static void addState(FNV1a& hash, const Processor& processor) {
  hash.addWord16(Word16::fromInt((int) processor.onDeckTask()));
  hash.addWord16(Word16::fromInt(processor.onDeckAddress()));
  hash.addWord16(processor.registers().l());
  hash.addWord16(processor.registers().t());
  hash.addWord16(processor.registers().m());
  hash.addWord16(processor.registers().ir());
  hash.addWord16(processor.memoryInterface().mar());
  for (int rsel = 0; rsel < R_COUNT; rsel++) {
    hash.addWord16(processor.registers().r(rsel));
  }
}

static unsigned int memoryHash(const XMMainMemory& mainMemory) {
  FNV1a hash;
  for (int address = 0; address < TRUE_MEMORY_WORDS; address++) {
    hash.addWord16(mainMemory.read(address));
  }
  return hash.hash();
}

static unsigned int samplesHash(const std::vector<unsigned short>& samples) {
  FNV1a hash;
  for (unsigned short sample : samples) {
    hash.addWord16(sample);
  }
  return hash.hash();
}

static std::vector<unsigned short> sawtooth() {
  std::vector<unsigned short> samples;
  unsigned short              sample = 0;
  for (int count = 0; count < SAMPLES; count++) {
    sample = Word16::fromInt(sample + STEP);
    samples.push_back(sample);
  }
  return samples;
}

static void storeSawtooth(XMMainMemory& memory) {
  for (int word = 0; word < SAWTOOTH_WORDS; word++) {
    memory.write(SAWTOOTH + word, SAWTOOTH_PROGRAM[word]);
  }
}

TEST_CASE("Alto II stores a Nova sawtooth to the Digital-Analog Converter at 177776B once xmsmall.dsk has booted: the AudioSink hears 1024 samples, the first at cycle 60000055 and the last at 60082500, and 61000000 microcycles match ContrAlto 2's, cycle by cycle" * doctest::skip(WITHOUT_XMSMALL)) {
  const int                 bootCycles  = 60000000;
  const int                 soundCycles = 1000000;
  const int                 totalCycles = bootCycles + soundCycles;
  const int                 firstSample = 60000055;
  const int                 lastSample  = 60082500;
  const PROMImageFiles      proms(AltoIIPROMs::folder());
  const MicroInstructionROM rom(&proms);
  const ConstantROM         constants(&proms);
  const NewDispatchPROMFile dispatch;
  DiskPackFile              pack(AltoIIDisks::path("xmsmall.dsk"));
  InputDevices              devices;
  AudioSinkSpy              sink;
  AudioDAC                  dac(&devices);
  XMMainMemory              mainMemory(&dac);
  AltoII                    alto(&rom, &constants, &mainMemory, AltoII::DEFAULT_HOST_ADDRESS);
  FNV1a                     trace;
  SteadyClock               clock;
  CycleProgress             progress(std::cout, clock, totalCycles, CycleProgress::TEN_MILLION);
  std::vector<int>          sampleCycles;
  alto.configureDispatchPROM(dispatch.prom());
  alto.loadPack(DiskUnit::DP0, &pack);
  alto.connectMouse(devices.mouse());
  dac.connect(&sink, alto.clock());
  for (int cycle = 0; cycle < totalCycles; cycle++) {
    if (cycle == bootCycles) {
      storeSawtooth(mainMemory);
      alto.loadableRegisters().loadR(PC, SAWTOOTH);
    }
    addState(trace, alto.processor());
    alto.cycle();
    progress.cycled();
    if (sink.samples().size() > sampleCycles.size()) {
      sampleCycles.push_back(cycle);
    }
  }
  addState(trace, alto.processor());
  CHECK(sink.samples() == sawtooth());
  CHECK(samplesHash(sink.samples()) == 0x7AC7F321u);
  REQUIRE(sampleCycles.size() == SAMPLES);
  CHECK(sampleCycles.front() == firstSample);
  CHECK(sampleCycles.back() == lastSample);
  CHECK(trace.hash() == 0x87294294u);
  CHECK(memoryHash(mainMemory) == 0xEA71F635u);
}
