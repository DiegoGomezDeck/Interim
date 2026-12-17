#include "doctest.h"

#include "cpu/ConstantMemory.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/MicroInstructionMemory.hpp"
#include "cpu/Task.hpp"
#include "fakes/IOAreaFake.hpp"
#include "system/AltoII.hpp"


class TaskingMicroInstructionMemoryFake : public MicroInstructionMemory {
private:
  static const unsigned int TASK = 2u << 16;

  const MicroInstruction _task;

public:
  TaskingMicroInstructionMemoryFake() :
  _task(TASK)
  {
  }

  const MicroInstruction& read(int address) const override {
    return _task;
  }
};

class AllOnesConstantMemoryFake : public ConstantMemory {
public:
  unsigned short read(int address) const override {
    return 0177777;
  }
};

TEST_CASE("AltoII connects the disk controller: its first sector pulse, at the end of the first cycle, wakes KSEC, which a TASK switches to") {
  const TaskingMicroInstructionMemoryFake microcode;
  const AllOnesConstantMemoryFake         constants;
  IOAreaFake                              devices;
  AltoII                                  alto(&microcode, &constants, &devices);
  alto.cycle();
  alto.cycle();
  CHECK(alto.processor().onDeckTask() == Task::EMULATOR);
  alto.cycle();
  CHECK(alto.processor().onDeckTask() == Task::KSEC);
}

TEST_CASE("AltoII connects the display controller: its first vertical blank scanline, at the end of cycle 3912, wakes MRT, which a TASK switches to; the screen it shows starts unlit") {
  const int                               firstVerticalBlankScanline = 3912;
  const TaskingMicroInstructionMemoryFake microcode;
  const AllOnesConstantMemoryFake         constants;
  IOAreaFake                              devices;
  AltoII                                  alto(&microcode, &constants, &devices);
  for (int cycle = 0; cycle < firstVerticalBlankScanline + 1; cycle++) {
    alto.cycle();
  }
  CHECK(alto.processor().onDeckTask() != Task::MRT);
  alto.cycle();
  CHECK(alto.processor().onDeckTask() == Task::MRT);
  CHECK(alto.frameBuffer().isBlack(0, 0));
}
