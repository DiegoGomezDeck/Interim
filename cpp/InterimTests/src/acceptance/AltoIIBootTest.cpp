#include "doctest.h"

#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/NewDispatchPROMFile.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "cpu/Processor.hpp"
#include "cpu/Task.hpp"
#include "files/PROMImageFiles.hpp"
#include "hashing/FNV1a.hpp"
#include "input/InputDevices.hpp"
#include "memory/XMMainMemory.hpp"
#include "words/Word16.hpp"

#include <stdexcept>


TEST_SUITE_BEGIN("acceptance");

static const bool WITHOUT_PROMS     = !AltoIIPROMs::present();
static const int  R_COUNT           = 32;
static const int  TRUE_MEMORY_WORDS = 0177000;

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

static unsigned int stateHash(const Processor& processor) {
  FNV1a hash;
  addState(hash, processor);
  return hash.hash();
}

static unsigned int memoryHash(const XMMainMemory& mainMemory) {
  FNV1a hash;
  for (int address = 0; address < TRUE_MEMORY_WORDS; address++) {
    hash.addWord16(mainMemory.read(address));
  }
  return hash.hash();
}

TEST_CASE("Alto II boot with no device wakeups: 100000 microcycles from reset match ContrAlto 2's, cycle by cycle (FNV-1a of task, MPC, L, T, M, IR, MAR and R before each cycle; ContrAlto run with every task but the emulator blocked and no key down)" * doctest::skip(WITHOUT_PROMS)) {
  const int                 cycles          = 100000;
  const unsigned int        contrAltoTrace  = 0x799D4345u;
  const unsigned int        contrAltoFinal  = 0x5AD3E8EDu;
  const unsigned int        contrAltoMemory = 0x13010223u;
  const PROMImageFiles      proms(AltoIIPROMs::folder());
  const MicroInstructionROM rom(&proms);
  const ConstantROM         constants(&proms);
  const NewDispatchPROMFile dispatch;
  InputDevices              devices;
  XMMainMemory              mainMemory(&devices);
  Processor                 processor(&rom, &constants, &mainMemory);
  FNV1a                     trace;
  processor.configureDispatchPROM(dispatch.prom());
  for (int cycle = 0; cycle < cycles; cycle++) {
    addState(trace, processor);
    processor.cycle();
  }
  CHECK(trace.hash() == contrAltoTrace);
  CHECK(stateHash(processor) == contrAltoFinal);
  CHECK(memoryHash(mainMemory) == contrAltoMemory);
}

TEST_CASE("Alto II boot with the disk sector task's wakeup as ContrAlto raises it after the first cycle: 6 microcycles match ContrAlto 2's, until KSEC's first task-specific function stops the run" * doctest::skip(WITHOUT_PROMS)) {
  const int                 cycles         = 6;
  const unsigned int        contrAltoTrace = 0x2C7FD6ECu;
  const unsigned int        contrAltoFinal = 0xE967D22Au;
  const PROMImageFiles      proms(AltoIIPROMs::folder());
  const MicroInstructionROM rom(&proms);
  const ConstantROM         constants(&proms);
  const NewDispatchPROMFile dispatch;
  InputDevices              devices;
  XMMainMemory              mainMemory(&devices);
  Processor                 processor(&rom, &constants, &mainMemory);
  FNV1a                     trace;
  processor.configureDispatchPROM(dispatch.prom());
  addState(trace, processor);
  processor.cycle();
  processor.priorityEncoder()->assertWakeup(Task::KSEC);
  for (int cycle = 1; cycle < cycles; cycle++) {
    addState(trace, processor);
    processor.cycle();
  }
  CHECK(trace.hash() == contrAltoTrace);
  CHECK(stateHash(processor) == contrAltoFinal);
  CHECK_THROWS_AS(processor.cycle(), std::logic_error);
}

TEST_SUITE_END();
