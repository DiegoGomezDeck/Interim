#include "doctest.h"

#include "cpu/ConstantMemory.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/MicroInstructionMemory.hpp"
#include "cpu/Task.hpp"
#include "fakes/AudioSinkSpy.hpp"
#include "fakes/IOAreaFake.hpp"
#include "fakes/PacketEncapsulationSpy.hpp"
#include "input/InputDevices.hpp"
#include "system/AltoII.hpp"

#include <vector>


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
  AltoII                                  alto(&microcode, &constants, &devices, AltoII::DEFAULT_HOST_ADDRESS);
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
  AltoII                                  alto(&microcode, &constants, &devices, AltoII::DEFAULT_HOST_ADDRESS);
  for (int cycle = 0; cycle < firstVerticalBlankScanline + 1; cycle++) {
    alto.cycle();
  }
  CHECK(alto.processor().onDeckTask() != Task::MRT);
  alto.cycle();
  CHECK(alto.processor().onDeckTask() == Task::MRT);
  CHECK(alto.frameBuffer().isBlack(0, 0));
}

TEST_CASE("AltoII connects an AudioSink to the Digital-Analog Converter: the words its memory stores at 177776B are samples, and the rest of the I/O area still goes to the host's devices") {
  const int                               dac          = 0177776;
  const int                               keyboardWord = 0177034;
  const unsigned short                    sample       = 0123456;
  const unsigned short                    keys         = 0054321;
  const std::vector<unsigned short>       samples      = {sample};
  const TaskingMicroInstructionMemoryFake microcode;
  const AllOnesConstantMemoryFake         constants;
  IOAreaFake                              devices;
  AudioSinkSpy                            sink;
  AltoII                                  alto(&microcode, &constants, &devices, AltoII::DEFAULT_HOST_ADDRESS);
  alto.connectAudioSink(&sink);
  alto.mainMemory().write(dac, sample);
  alto.mainMemory().write(keyboardWord, keys);
  CHECK(sink.samples() == samples);
  CHECK(devices.read(keyboardWord) == keys);
}

TEST_CASE("AltoII reads 0 at 177776B with the host's InputDevices, as ContrAlto 2 reads its write-only DAC") {
  const int                               dac       = 0177776;
  const unsigned short                    fullScale = 0177777;
  const unsigned short                    zero      = 0;
  const TaskingMicroInstructionMemoryFake microcode;
  const AllOnesConstantMemoryFake         constants;
  InputDevices                            devices;
  AltoII                                  alto(&microcode, &constants, &devices, AltoII::DEFAULT_HOST_ADDRESS);
  alto.mainMemory().write(dac, fullScale);
  CHECK(alto.mainMemory().read(dac) == zero);
}

TEST_CASE("AltoII attaches a host interface to its Ethernet controller, which registers as the interface's receiver") {
  const TaskingMicroInstructionMemoryFake microcode;
  const AllOnesConstantMemoryFake         constants;
  IOAreaFake                              devices;
  AltoII                                  alto(&microcode, &constants, &devices, AltoII::DEFAULT_HOST_ADDRESS);
  PacketEncapsulationSpy                  hostInterface;
  alto.attachHostInterface(&hostInterface);
  CHECK(hostInterface.hasReceiver());
}

TEST_CASE("AltoII is built with its Ethernet host address, a jumper on the backplane for the machine's life, which RSNF reads onto BUS[8-15] (manual 3.4)") {
  const int                            hostAddress = 0123;
  const unsigned short                 bus         = 0177523;
  const RSNFMicroInstructionMemoryFake microcode;
  const AllOnesConstantMemoryFake      constants;
  IOAreaFake                           devices;
  AltoII                               alto(&microcode, &constants, &devices, hostAddress);
  alto.cycle();
  CHECK(alto.processor().registers().l() == bus);
}

TEST_CASE("AltoII's default Ethernet host address is 42B, which RSNF reads onto BUS[8-15] (manual 3.4)") {
  const unsigned short                 bus = 0177442;
  const RSNFMicroInstructionMemoryFake microcode;
  const AllOnesConstantMemoryFake      constants;
  IOAreaFake                           devices;
  AltoII                               alto(&microcode, &constants, &devices, AltoII::DEFAULT_HOST_ADDRESS);
  alto.cycle();
  CHECK(alto.processor().registers().l() == bus);
}
