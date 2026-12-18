#include "doctest.h"

#include "audio/AudioDAC.hpp"
#include "cpu/ConstantMemory.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/MicroInstructionMemory.hpp"
#include "cpu/Task.hpp"
#include "fakes/IOAreaFake.hpp"
#include "fakes/PacketEncapsulationSpy.hpp"
#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"
#include "input/KeysetKey.hpp"
#include "input/MouseButton.hpp"
#include "memory/MainMemory.hpp"
#include "memory/XMMainMemory.hpp"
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

class RSNFMicroInstructionMemoryFake : public MicroInstructionMemory {
private:
  static const unsigned int BUS_NONE_RSNF_LOAD_L = (2u << 20) | (016u << 16) | (1u << 10);

  const MicroInstruction _rsnf;

public:
  RSNFMicroInstructionMemoryFake() :
  _rsnf(BUS_NONE_RSNF_LOAD_L)
  {
  }

  const MicroInstruction& read(int address) const override {
    return _rsnf;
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
  XMMainMemory                            mainMemory(&devices);
  AltoII                                  alto(&microcode, &constants, &mainMemory, AltoII::DEFAULT_HOST_ADDRESS);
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
  XMMainMemory                            mainMemory(&devices);
  AltoII                                  alto(&microcode, &constants, &mainMemory, AltoII::DEFAULT_HOST_ADDRESS);
  for (int cycle = 0; cycle < firstVerticalBlankScanline + 1; cycle++) {
    alto.cycle();
  }
  CHECK(alto.processor().onDeckTask() != Task::MRT);
  alto.cycle();
  CHECK(alto.processor().onDeckTask() == Task::MRT);
  CHECK(alto.frameBuffer().isBlack(0, 0));
}

TEST_CASE("AltoII connects a host interface to its Ethernet controller, which registers as the interface's receiver") {
  const TaskingMicroInstructionMemoryFake microcode;
  const AllOnesConstantMemoryFake         constants;
  IOAreaFake                              devices;
  XMMainMemory                            mainMemory(&devices);
  AltoII                                  alto(&microcode, &constants, &mainMemory, AltoII::DEFAULT_HOST_ADDRESS);
  PacketEncapsulationSpy                  hostInterface;
  alto.connectHostInterface(&hostInterface);
  CHECK(hostInterface.hasReceiver());
}

TEST_CASE("AltoII is built with its Ethernet host address, a jumper on the backplane for the machine's life, which RSNF reads onto BUS[8-15] (manual 3.4)") {
  const int                            hostAddress = 0123;
  const unsigned short                 bus         = 0177523;
  const RSNFMicroInstructionMemoryFake microcode;
  const AllOnesConstantMemoryFake      constants;
  IOAreaFake                           devices;
  XMMainMemory                         mainMemory(&devices);
  AltoII                               alto(&microcode, &constants, &mainMemory, hostAddress);
  alto.cycle();
  CHECK(alto.processor().registers().l() == bus);
}

TEST_CASE("AltoII's default Ethernet host address is 42B, which RSNF reads onto BUS[8-15] (manual 3.4)") {
  const unsigned short                 bus = 0177442;
  const RSNFMicroInstructionMemoryFake microcode;
  const AllOnesConstantMemoryFake      constants;
  IOAreaFake                           devices;
  XMMainMemory                         mainMemory(&devices);
  AltoII                               alto(&microcode, &constants, &mainMemory, AltoII::DEFAULT_HOST_ADDRESS);
  alto.cycle();
  CHECK(alto.processor().registers().l() == bus);
}

TEST_CASE("AltoII's main memory reads the I/O area, 177000B to 177777B, without effects: reading every address twice through the host's devices and DAC gives the same words") {
  const int                               firstIOAddress = 0177000;
  const int                               lastIOAddress  = 0177777;
  const TaskingMicroInstructionMemoryFake microcode;
  const AllOnesConstantMemoryFake         constants;
  InputDevices                            devices;
  AudioDAC                                dac(&devices);
  XMMainMemory                            mainMemory(&dac);
  AltoII                                  alto(&microcode, &constants, &mainMemory, AltoII::DEFAULT_HOST_ADDRESS);
  devices.keyDown(AltoKey::A);
  devices.mouseButtonDown(MouseButton::RED);
  devices.keysetKeyDown(KeysetKey::KEY_1);
  devices.mouseMoved(3, -2);
  const MainMemory& memory = alto.mainMemory();
  for (int address = firstIOAddress; address <= lastIOAddress; address++) {
    const unsigned short first = memory.read(address, Task::EMULATOR, false);
    CHECK(memory.read(address, Task::EMULATOR, false) == first);
  }
}
