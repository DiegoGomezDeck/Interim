#include "doctest.h"

#include "AltoIIRunner.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "cpu/ConstantMemory.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/MicroInstructionMemory.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "input/InputDevices.hpp"
#include "platform/DiskPackFile.hpp"
#include "platform/PROMImageFiles.hpp"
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

TEST_CASE("AltoIIRunner boots xmsmall.dsk with the real PROMs until the first _SLOCATION, in its 94th frame, 9199543 microcycles from reset, as the disk boot acceptance test" * doctest::skip(!AltoIIPROMs::present() || !AltoIIDisks::present("xmsmall.dsk"))) {
  const long long           slocationCycle = 9199543;
  const int                 frames         = (int) (slocationCycle / AltoIIRunner::CYCLES_PER_FRAME) + 1;
  const PROMImageFiles      proms(AltoIIPROMs::folder());
  const MicroInstructionROM rom(&proms);
  const ConstantROM         constants(&proms);
  const DiskPackFile        pack(AltoIIDisks::path("xmsmall.dsk"));
  InputDevices              devices;
  AltoII                    alto(&rom, &constants, &devices);
  AltoIIRunner              runner(&alto);
  alto.loadPack(0, &pack);
  for (int frame = 1; frame < frames; frame++) {
    runner.runFrame();
  }
  CHECK(!runner.isHalted());
  runner.runFrame();
  CHECK(runner.isHalted());
  CHECK(runner.cycles() == slocationCycle);
  CHECK(runner.haltReason() == "task-specific function not emulated yet");
}
