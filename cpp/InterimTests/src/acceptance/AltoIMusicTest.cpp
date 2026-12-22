#include "doctest.h"

#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIPROMs.hpp"
#include "acceptance/AltoPROMs.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "cpu/MicroInstructionBank.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "disk/DiskUnit.hpp"
#include "fakes/AudioSinkSpy.hpp"
#include "files/DiskPackFile.hpp"
#include "files/ROMFolderPROMs.hpp"
#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"
#include "input/KeyboardCharacters.hpp"
#include "microcode/Task.hpp"
#include "progress/CycleProgress.hpp"
#include "progress/SteadyClock.hpp"
#include "system/Alto.hpp"
#include "system/AltoBoards.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoISystem.hpp"

#include <algorithm>
#include <functional>
#include <iostream>
#include <string>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const AltoISystem          ALTO_I;
static const OneKRAMConfiguration ONE_K_RAM;

static const bool WITHOUT_MUSIC   = !AltoIPROMs::present() || !AltoIIDisks::present("music.dsk");
static const int  KEY_DOWN_CYCLES = 200000;
static const int  KEY_UP_CYCLES   = 200000;
static const int  LF_DOWN_CYCLE   = 421600000;
static const int  LF_UP_CYCLE     = 421800000;

struct KeyStroke {
  int     cycle;
  AltoKey key;
  bool    down;
};

static void type(std::vector<KeyStroke>& strokes, int firstCycle, const std::string& text) {
  const KeyboardCharacters keyboard;
  int                      cycle = firstCycle;
  for (const char character : text) {
    const bool    shifted = keyboard.isShifted(character);
    const AltoKey key     = keyboard.keyOf(character);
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
  strokes.push_back({LF_DOWN_CYCLE, AltoKey::LF, true});
  strokes.push_back({LF_UP_CYCLE, AltoKey::LF, false});
  return strokes;
}

TEST_CASE("Alto I plays the Smalltalk-72 Music System from music.dsk: the date typed at 30000000, \"@hh\" at 60000000 RAMLOADs Saunders' FM microcode and the emulator task runs from RAM0, \"resume hh.sv2\" at 200000000 and \"hh p\" with LF at 420000000 play: no sample reaches the DAC before the LF, then samples come, each in a later cycle than the one before, still in the last 1000000 microcycles before 470000000, and swing both ways about the DAC's midscale, 100000B, over at least a quarter of its range" * doctest::skip(WITHOUT_MUSIC) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const int                    cycles               = 470000000;
  const int                    lastCycles           = 1000000;
  const unsigned short         midscale             = 0100000;
  const unsigned short         quarterRange         = 040000;
  const ROMFolderPROMs         proms                = AltoPROMs::of(ALTO_I);
  const std::vector<KeyStroke> strokes              = playHH();
  DiskPackFile                 pack(AltoIIDisks::path("music.dsk"));
  AudioSinkSpy                 sink;
  Alto                         alto(&proms, &ALTO_I, &ONE_K_RAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none());
  AltoHardware&                machine              = *alto.machine();
  InputDevices&                devices              = *alto.devices();
  SteadyClock                  clock;
  CycleProgress                progress(std::cout, clock, cycles, CycleProgress::TEN_MILLION);
  size_t                       nextStroke           = 0;
  int                          emulatorCyclesInRAM0 = 0;
  machine.loadPack(DiskUnit::DP0, &pack);
  alto.connectAudioSink(&sink);
  for (int cycle = 0; cycle < cycles; cycle++) {
    for (; nextStroke < strokes.size() && strokes[nextStroke].cycle <= cycle; nextStroke++) {
      const KeyStroke& stroke = strokes[nextStroke];
      if (stroke.down) {
        devices.keyDown(stroke.key);
      } else {
        devices.keyUp(stroke.key);
      }
    }
    emulatorCyclesInRAM0 += machine.processor().onDeckTask() == Task::EMULATOR && machine.processor().bank(Task::EMULATOR) == MicroInstructionBank::RAM0 ? 1 : 0;
    machine.cycle();
    progress.cycled();
  }
  CHECK(emulatorCyclesInRAM0 > 0);
  REQUIRE(!sink.cycles().empty());
  CHECK(sink.cycles().front() > LF_DOWN_CYCLE);
  CHECK(sink.cycles().back() >= cycles - lastCycles);
  CHECK(std::adjacent_find(sink.cycles().begin(), sink.cycles().end(), std::greater_equal<long long>()) == sink.cycles().end());
  const unsigned short lowest  = *std::min_element(sink.samples().begin(), sink.samples().end());
  const unsigned short highest = *std::max_element(sink.samples().begin(), sink.samples().end());
  CHECK(lowest < midscale);
  CHECK(highest > midscale);
  CHECK(highest - lowest >= quarterRange);
}

TEST_SUITE_END();
