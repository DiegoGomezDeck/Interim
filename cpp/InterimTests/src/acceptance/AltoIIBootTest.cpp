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

#include <map>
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

TEST_CASE("Alto II boot with no device wakeups: within 100000 microcycles from reset the emulator task's NOVEM (AltoIICode3.mu) has stored, through Q0 to Q6, the boot disk command block at 1: 1 at 1 and at 2, the command TOTUWC, 44000, at 3, header and label to 402, data to 1, the Ethernet input buffer, 400 words at 1, in EICLOC and EIPLOC (604B, 605B), and the block's address 1 in KBLK (521B, KBLKADR in AltoConsts23.mu), and nothing else, and the emulator loops on location 1, whose 1 is JMP 1, with no other task run" * doctest::skip(WITHOUT_PROMS)) {
  const int                 cycles        = 100000;
  const int                 loopingCycles = 50000;
  const int                 pc            = 6;
  const int                 bootLoop      = 1;
  const std::map<int, int>  stored        = { { 1, 1 }, { 2, 1 }, { 3, 044000 }, { 4, 0402 }, { 5, 0402 }, { 6, 1 }, { 0521, 1 }, { 0604, 0400 }, { 0605, 1 } };
  const PROMImageFiles      proms(AltoIIPROMs::folder());
  const MicroInstructionROM rom(&proms);
  const ConstantROM         constants(&proms);
  const NewDispatchPROMFile dispatch;
  InputDevices              devices;
  XMMainMemory              mainMemory(&devices);
  Processor                 processor(&rom, &constants, &mainMemory);
  std::map<int, int>        nonZero;
  int                       cyclesAway    = 0;
  int                       otherTasks    = 0;
  processor.configureDispatchPROM(dispatch.prom());
  for (int cycle = 0; cycle < cycles; cycle++) {
    const unsigned short address = processor.registers().r(pc);
    cyclesAway += cycle >= cycles - loopingCycles && address != bootLoop && address != bootLoop + 1 ? 1 : 0;
    otherTasks += processor.onDeckTask() == Task::EMULATOR ? 0 : 1;
    processor.cycle();
  }
  for (int address = 0; address < TRUE_MEMORY_WORDS; address++) {
    if (mainMemory.read(address) != 0) {
      nonZero[address] = mainMemory.read(address);
    }
  }
  CHECK(nonZero == stored);
  CHECK(cyclesAway == 0);
  CHECK(otherTasks == 0);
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
