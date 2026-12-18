#include "doctest.h"

#include "AltoIIRunner.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "cpu/ConstantMemory.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/MicroInstructionMemory.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "disk/DiskUnit.hpp"
#include "display/FrameBuffer.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"
#include "hashing/FNV1a.hpp"
#include "input/InputDevices.hpp"
#include "system/AltoII.hpp"

#include <stdexcept>
#include <string>


class NOPMicroInstructionMemoryFake : public MicroInstructionMemory {
private:
  const MicroInstruction _nop;

public:
  NOPMicroInstructionMemoryFake() :
    _nop(0u)
  {
  }

  const MicroInstruction& read(int address) const override {
    return _nop;
  }

};

class FailingMicroInstructionMemoryFake : public NOPMicroInstructionMemoryFake {
private:
  static const int SUCCESSFUL_READS = 1000;

  mutable int _reads;

public:
  static const char* const FAILURE;

  FailingMicroInstructionMemoryFake() :
    _reads(0)
  {
  }

  const MicroInstruction& read(int address) const override {
    _reads++;
    if (_reads > SUCCESSFUL_READS) {
      throw std::logic_error(FAILURE);
    }
    return NOPMicroInstructionMemoryFake::read(address);
  }

};

const char* const FailingMicroInstructionMemoryFake::FAILURE = "not emulated yet";

static unsigned int frameHash(const FrameBuffer& frame) {
  FNV1a hash;
  for (int scanline = 0; scanline < FrameBuffer::HEIGHT; scanline++) {
    for (int word = 0; word < FrameBuffer::SCANLINE_WORDS; word++) {
      hash.addWord16(frame.word(scanline, word));
    }
  }
  return hash.hash();
}

class ZeroConstantMemoryFake : public ConstantMemory {
public:
  unsigned short read(int address) const override {
    return 0;
  }

};

TEST_CASE("AltoIIRunner runs a frame of the browser's animation, 1/60 s, as 98039 microcycles of 170 ns") {
  const double nanoseconds      = 1e9;
  const double framesPerSecond  = 60;
  const double cycleNanoseconds = 170;
  CHECK(AltoIIRunner::CYCLES_PER_FRAME == (int) (nanoseconds / framesPerSecond / cycleNanoseconds));
}

TEST_CASE("AltoIIRunner cycles the AltoII CYCLES_PER_FRAME times each frame") {
  const NOPMicroInstructionMemoryFake microcode;
  const ZeroConstantMemoryFake        constants;
  InputDevices                        devices;
  AltoII                              alto(&microcode, &constants, &devices);
  AltoIIRunner                        runner(&alto);
  CHECK(runner.cycles() == 0);
  runner.runFrame();
  CHECK(runner.cycles() == AltoIIRunner::CYCLES_PER_FRAME);
  runner.runFrame();
  CHECK(runner.cycles() == 2 * AltoIIRunner::CYCLES_PER_FRAME);
  CHECK(!runner.isHalted());
}

TEST_CASE("AltoIIRunner cycles the AltoII the cycles it is asked to run") {
  const NOPMicroInstructionMemoryFake microcode;
  const ZeroConstantMemoryFake        constants;
  InputDevices                        devices;
  AltoII                              alto(&microcode, &constants, &devices);
  AltoIIRunner                        runner(&alto);
  runner.run(1000);
  CHECK(runner.cycles() == 1000);
  runner.run(49019);
  CHECK(runner.cycles() == 50019);
  runner.run(0);
  CHECK(runner.cycles() == 50019);
  CHECK(!runner.isHalted());
}

TEST_CASE("AltoIIRunner halts when the AltoII meets what is not emulated yet, keeps why, and runs no more cycles") {
  const FailingMicroInstructionMemoryFake microcode;
  const ZeroConstantMemoryFake            constants;
  InputDevices                            devices;
  AltoII                                  alto(&microcode, &constants, &devices);
  AltoIIRunner                            runner(&alto);
  runner.runFrame();
  CHECK(runner.isHalted());
  CHECK(runner.haltReason() == std::string(FailingMicroInstructionMemoryFake::FAILURE));
  const long long haltedAt = runner.cycles();
  runner.runFrame();
  CHECK(runner.cycles() == haltedAt);
}

TEST_CASE("AltoIIRunner boots xmsmall.dsk with the real PROMs to the Alto Executive with no halt: in frame 613, the first past 60000000 microcycles, the FrameBuffer equals ContrAlto 2's at 60000000, banner, prompt and cursor, as the display acceptance test" * doctest::skip(!AltoIIPROMs::present() || !AltoIIDisks::present("xmsmall.dsk"))) {
  const long long           executiveCycle = 60000000;
  const int                 frames         = (int) (executiveCycle / AltoIIRunner::CYCLES_PER_FRAME) + 1;
  const unsigned int        contrAltoFrame = 0x10F28894u;
  const PROMImageFiles      proms(AltoIIPROMs::folder());
  const MicroInstructionROM rom(&proms);
  const ConstantROM         constants(&proms);
  DiskPackFile              pack(AltoIIDisks::path("xmsmall.dsk"));
  InputDevices              devices;
  AltoII                    alto(&rom, &constants, &devices);
  AltoIIRunner              runner(&alto);
  alto.loadPack(DiskUnit::DP0, &pack);
  for (int frame = 0; frame < frames; frame++) {
    runner.runFrame();
  }
  CHECK(!runner.isHalted());
  CHECK(runner.haltReason() == "");
  CHECK(runner.cycles() == (long long) frames * AltoIIRunner::CYCLES_PER_FRAME);
  CHECK(frameHash(alto.frameBuffer()) == contrAltoFrame);
}
