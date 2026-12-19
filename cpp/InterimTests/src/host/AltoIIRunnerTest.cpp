#include "doctest.h"

#include "AltoIIRunner.hpp"
#include "audio/AudioDAC.hpp"
#include "cpu/NoDispatchPROM.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "fakes/NOPMicroInstructionMemoryFake.hpp"
#include "fakes/ZeroConstantMemoryFake.hpp"
#include "input/InputDevices.hpp"
#include "memory/XMMainMemory.hpp"
#include "system/AltoII.hpp"
#include "system/AltoIIXMSystemType.hpp"
#include "timing/AltoTiming.hpp"

#include <string>


static const AltoIIXMSystemType   ALTO_II_XM;
static const OneKRAMConfiguration ONE_K_RAM;
static const NoDispatchPROM       NO_DISPATCH_PROM;

static const int FIELD_CYCLES = (int) AltoTiming::FIELD_CYCLES;

class FailingMicroInstructionMemoryFake : public NOPMicroInstructionMemoryFake {
private:
  static const int          SUCCESSFUL_READS = 1000;
  static const unsigned int F1_14            = 014u << 16;

  const MicroInstruction _unemulated;
  mutable int            _reads;

public:
  static const char* const FAILURE;

  FailingMicroInstructionMemoryFake() :
    _unemulated(F1_14),
    _reads(0)
  {
  }

  const MicroInstruction& read(int address) const override {
    _reads++;
    if (_reads > SUCCESSFUL_READS) {
      return _unemulated;
    }
    return NOPMicroInstructionMemoryFake::read(address);
  }

};

const char* const FailingMicroInstructionMemoryFake::FAILURE = "task 0 (emulator) mpc 0: F1 14 not emulated yet";

TEST_CASE("AltoIIRunner cycles the AltoII the cycles it is asked to run") {
  const NOPMicroInstructionMemoryFake microcode;
  const ZeroConstantMemoryFake        constants;
  InputDevices                        devices;
  AudioDAC                            dac(&devices);
  XMMainMemory                        mainMemory(&dac);
  AltoII                              alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoII::DEFAULT_HOST_ADDRESS);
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
  AudioDAC                                dac(&devices);
  XMMainMemory                            mainMemory(&dac);
  AltoII                                  alto(&microcode, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, &NO_DISPATCH_PROM, AltoII::DEFAULT_HOST_ADDRESS);
  AltoIIRunner                            runner(&alto);
  runner.run(FIELD_CYCLES);
  CHECK(runner.isHalted());
  CHECK(runner.haltReason() == std::string(FailingMicroInstructionMemoryFake::FAILURE));
  const long long haltedAt = runner.cycles();
  runner.run(FIELD_CYCLES);
  CHECK(runner.cycles() == haltedAt);
}
