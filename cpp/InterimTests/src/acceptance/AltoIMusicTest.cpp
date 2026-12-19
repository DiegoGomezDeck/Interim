#include "doctest.h"

#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIHashes.hpp"
#include "acceptance/AltoIPROMs.hpp"
#include "acceptance/NewDispatchPROMFile.hpp"
#include "audio/AudioDAC.hpp"
#include "cpu/AltoIConstantPROMs.hpp"
#include "cpu/AltoIMicrocodePROMs.hpp"
#include "cpu/AltoISystemType.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "cpu/RAMRelatedFunctions.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/Task.hpp"
#include "disk/DiskUnit.hpp"
#include "fakes/AudioSinkSpy.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"
#include "hashing/FNV1a.hpp"
#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"
#include "memory/AltoIMainMemory.hpp"
#include "progress/CycleProgress.hpp"
#include "progress/SteadyClock.hpp"
#include "system/AltoII.hpp"

#include <algorithm>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const bool WITHOUT_MUSIC   = !AltoIPROMs::present() || !AltoIIDisks::present("music.dsk");
static const int  KEY_DOWN_CYCLES = 200000;
static const int  KEY_UP_CYCLES   = 200000;

struct KeyStroke {
  int     cycle;
  AltoKey key;
  bool    down;
};

static AltoKey keyOf(char character) {
  const AltoKey letters[] = { AltoKey::A, AltoKey::B, AltoKey::C, AltoKey::D, AltoKey::E, AltoKey::F, AltoKey::G,
                              AltoKey::H, AltoKey::I, AltoKey::J, AltoKey::K, AltoKey::L, AltoKey::M, AltoKey::N,
                              AltoKey::O, AltoKey::P, AltoKey::Q, AltoKey::R, AltoKey::S, AltoKey::T, AltoKey::U,
                              AltoKey::V, AltoKey::W, AltoKey::X, AltoKey::Y, AltoKey::Z };
  const AltoKey digits[]  = { AltoKey::DIGIT_0, AltoKey::DIGIT_1, AltoKey::DIGIT_2, AltoKey::DIGIT_3, AltoKey::DIGIT_4,
                              AltoKey::DIGIT_5, AltoKey::DIGIT_6, AltoKey::DIGIT_7, AltoKey::DIGIT_8, AltoKey::DIGIT_9 };
  if (character >= 'a' && character <= 'z') {
    return letters[character - 'a'];
  }
  if (character >= '0' && character <= '9') {
    return digits[character - '0'];
  }
  switch (character) {
    case ' ':
      return AltoKey::SPACE;
    case '/':
      return AltoKey::SLASH;
    case '.':
      return AltoKey::PERIOD;
    case '@':
      return AltoKey::DIGIT_2;
    case '\n':
      return AltoKey::RETURN;
    default:
      throw std::logic_error(std::string("no key for '") + character + "'");
  }
}

static void type(std::vector<KeyStroke>& strokes, int firstCycle, const std::string& text) {
  int cycle = firstCycle;
  for (const char character : text) {
    const bool    shifted = character == '@';
    const AltoKey key     = keyOf(character);
    if (shifted) {
      strokes.push_back({cycle, AltoKey::SHIFT_LEFT, true});
    }
    strokes.push_back({cycle, key, true});
    strokes.push_back({cycle + KEY_DOWN_CYCLES, key, false});
    if (shifted) {
      strokes.push_back({cycle + KEY_DOWN_CYCLES, AltoKey::SHIFT_LEFT, false});
    }
    cycle += KEY_DOWN_CYCLES + KEY_UP_CYCLES;
  }
}

static std::vector<KeyStroke> playHH() {
  std::vector<KeyStroke> strokes;
  type(strokes, 30000000, "12/18 1200\n");
  type(strokes, 60000000, "@hh\n");
  type(strokes, 200000000, "resume hh.sv2\n");
  type(strokes, 420000000, "hh p");
  strokes.push_back({421600000, AltoKey::LF, true});
  strokes.push_back({421800000, AltoKey::LF, false});
  return strokes;
}

static unsigned int samplesHash(const std::vector<unsigned short>& samples) {
  FNV1a hash;
  for (const unsigned short sample : samples) {
    hash.addWord16(sample);
  }
  return hash.hash();
}

TEST_CASE("Alto I plays the Smalltalk-72 Music System from music.dsk as ContrAlto 2's Alto I does with the manual's MAR_ in cycle 6: the date typed at 30000000, \"@hh\" at 60000000 RAMLOADs Saunders' FM microcode with its own memory refresh task, each RDRAM and WRTRAM stopping the system clock for one cycle as in the local ContrAlto 2 oracle patch, so the emulator task's first SWMODE is on deck at microcycle 74551600, and silent-boots, \"resume hh.sv2\" at 200000000 and \"hh p\" with LF at 420000000 play; the first sample reaches the DAC at cycle 460070146, the last one before 470000000 at 469999840 (Interim's stamp), each in a later cycle than the one before, and at 470000000 the 22115 samples, the processor, the S registers, the memory and the screen equal ContrAlto 2's, patched to let an Alto I MAR_ in cycle 6, to the manual's 224-microcycle scanline and 98000-microcycle field and to stop the system clock on RDRAM and WRTRAM (alto-i harness contralto-alto-i-manual-mar.patch, contralto-video-timing.patch, contralto-clock-stop.patch; cram-clock-stop alto-i ref-music-AltoI-video-timing-manual-mar-clock-stop)" * doctest::skip(WITHOUT_MUSIC)) {
  const int                    cycles               = 470000000;
  const int                    firstSample          = 460070146;
  const int                    lastSample           = 469999840;
  const size_t                 contrAltoSamples     = 22115;
  const unsigned int           contrAltoSamplesHash = 0x10650561u;
  const unsigned int           contrAltoState       = 0xF720F8A6u;
  const unsigned int           contrAltoS           = 0x6AEC8AF0u;
  const unsigned int           contrAltoMemory      = 0xE3BFFD06u;
  const unsigned int           contrAltoFrame       = 0x2C8B5D89u;
  const int                    swmodeCycle          = 74551600;
  const SpecialFunction1       swmode               = RAMRelatedFunctions::SWMODE;
  const PROMImageFiles         proms(AltoIPROMs::folder());
  const AltoIMicrocodePROMs    microcodePROMs;
  const AltoIConstantPROMs     constantPROMs;
  const AltoISystemType        altoI;
  const NewDispatchPROMFile    dispatch;
  const MicroInstructionROM    rom(&proms, &microcodePROMs);
  const ConstantROM            constants(&proms, &constantPROMs);
  const std::vector<KeyStroke> strokes              = playHH();
  DiskPackFile                 pack(AltoIIDisks::path("music.dsk"));
  InputDevices                 devices;
  AudioSinkSpy                 sink;
  AudioDAC                     dac(&devices);
  AltoIMainMemory              mainMemory(&dac);
  AltoII                       alto(&rom, &constants, &mainMemory, AltoII::DEFAULT_HOST_ADDRESS);
  SteadyClock                  clock;
  CycleProgress                progress(std::cout, clock, cycles, CycleProgress::TEN_MILLION);
  size_t                       nextStroke           = 0;
  alto.configureSystemType(&altoI);
  alto.configureDispatchPROM(dispatch.prom());
  alto.loadPack(DiskUnit::DP0, &pack);
  alto.connectMouse(devices.mouse());
  dac.connect(&sink, alto.clock());
  for (int cycle = 0; cycle < cycles; cycle++) {
    for (; nextStroke < strokes.size() && strokes[nextStroke].cycle <= cycle; nextStroke++) {
      const KeyStroke& stroke = strokes[nextStroke];
      if (stroke.down) {
        devices.keyDown(stroke.key);
      } else {
        devices.keyUp(stroke.key);
      }
    }
    if (cycle == swmodeCycle) {
      CHECK(alto.processor().onDeckTask() == Task::EMULATOR);
      CHECK(rom.read(alto.processor().onDeckAddress()).f1() == swmode);
    }
    alto.cycle();
    progress.cycled();
  }
  REQUIRE(!sink.cycles().empty());
  CHECK(sink.cycles().front() == firstSample);
  CHECK(sink.cycles().back() == lastSample);
  CHECK(std::adjacent_find(sink.cycles().begin(), sink.cycles().end(), std::greater_equal<long long>()) == sink.cycles().end());
  CHECK(sink.samples().size() == contrAltoSamples);
  CHECK(samplesHash(sink.samples()) == contrAltoSamplesHash);
  CHECK(AltoIIHashes::state(alto.processor()) == contrAltoState);
  CHECK(AltoIIHashes::s(alto.processor()) == contrAltoS);
  CHECK(AltoIIHashes::memory(mainMemory) == contrAltoMemory);
  CHECK(AltoIIHashes::frame(alto.frameBuffer()) == contrAltoFrame);
}

TEST_SUITE_END();
