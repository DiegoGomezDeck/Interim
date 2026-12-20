#include "doctest.h"

#include "cpu/ALUFunction.hpp"
#include "cpu/BusSource.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "fakes/IOAreaFake.hpp"
#include "memory/AltoIMainMemory.hpp"
#include "memory/MemoryInterface.hpp"
#include "microcode/Task.hpp"
#include "system/AltoISystemType.hpp"


static const int RSEL_OFFSET = 27;
static const int ALUF_OFFSET = 23;
static const int BS_OFFSET   = 20;
static const int F1_OFFSET   = 16;
static const int R37         = 037;
static const int R36         = 036;

static MicroInstruction microInstruction(int rsel, SpecialFunction1 f1) {
  return MicroInstruction(((unsigned int) rsel << RSEL_OFFSET) | ((unsigned int) ALUFunction::BUS << ALUF_OFFSET) |
                          ((unsigned int) BusSource::READ_R << BS_OFFSET) | ((unsigned int) f1 << F1_OFFSET));
}

TEST_CASE("AltoISystemType makes the Alto I memory interface: MAR_ waits for cycle 6 and _MD outside a reference with MAR even reads 0 (Alto I MEM INT p.1, p.3)") {
  const unsigned short   zero            = 0;
  const int              ended           = 6;
  IOAreaFake             devices;
  AltoIMainMemory        mainMemory(&devices);
  const AltoISystemType  altoI;
  MemoryInterface* const memoryInterface = altoI.newMemoryInterface(&mainMemory);
  CHECK(memoryInterface->readMD() == zero);
  memoryInterface->loadMAR(0, Task::EMULATOR, false, false);
  for (int cycle = 2; cycle < ended; cycle++) {
    memoryInterface->cycle();
    CHECK_FALSE(memoryInterface->isReadyForMAR());
  }
  memoryInterface->cycle();
  CHECK(memoryInterface->isReadyForMAR());
  delete memoryInterface;
}

TEST_CASE("AltoISystemType blocks a task on F1 BLOCK, as every Alto does (manual 2.4)") {
  const AltoISystemType altoI;
  CHECK(altoI.blocks(microInstruction(R36, SpecialFunction1::BLOCK), Task::KSEC));
  CHECK(altoI.blocks(microInstruction(R36, SpecialFunction1::BLOCK), Task::MRT));
}

TEST_CASE("AltoISystemType does not block a task on MAR_ R37: the refresh clears the MRT request whatever task runs, through WAKEMRT's reset, not the task's BLOCK (Alto I MEM INT p.1 74279 #68)") {
  const AltoISystemType altoI;
  CHECK_FALSE(altoI.blocks(microInstruction(R37, SpecialFunction1::LOAD_MAR), Task::MRT));
  CHECK_FALSE(altoI.blocks(microInstruction(R37, SpecialFunction1::LOAD_MAR), Task::EMULATOR));
  CHECK_FALSE(altoI.blocks(microInstruction(R37, SpecialFunction1::LOAD_MAR), Task::DWT));
}

TEST_CASE("AltoISystemType clears WAKEMRT on MAR_ R37, the refresh reference, in any task, as WAKEMRT 74279 #68 is reset by NAND(MISYSCLK, MAR_, SELR37) and SELR37 = AND(RSEL0-4) of the MIR is not gated by the task (Alto I MEM INT p.1, control p.7 #32): AltoCode24's MRT has no BLOCK, unlike AltoIIMRT16K.mu, \"This version assumes MRTACT is cleared by BLOCK, not MAR_ R37\" (manual 2.3 rule d); ContrAlto 2 MemoryRefreshTask clears it only in MRT") {
  const AltoISystemType altoI;
  CHECK(altoI.clearsWAKEMRT(microInstruction(R37, SpecialFunction1::LOAD_MAR)));
  CHECK_FALSE(altoI.clearsWAKEMRT(microInstruction(R36, SpecialFunction1::LOAD_MAR)));
  CHECK_FALSE(altoI.clearsWAKEMRT(microInstruction(R37, SpecialFunction1::NONE)));
}
