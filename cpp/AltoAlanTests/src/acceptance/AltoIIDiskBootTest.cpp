#include "doctest.h"

#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/FNV1a.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "cpu/Processor.hpp"
#include "fakes/IdleKeyboardIOAreaFake.hpp"
#include "memory/MainMemory.hpp"
#include "platform/DiskPackFile.hpp"
#include "platform/PROMImageFiles.hpp"
#include "system/AltoII.hpp"
#include "words/Word16.hpp"

#include <stdexcept>


static const bool WITHOUT_PROMS     = !AltoIIPROMs::present();
static const bool WITHOUT_XMSMALL   = WITHOUT_PROMS || !AltoIIDisks::present("xmsmall.dsk");
static const bool WITHOUT_DIAG      = WITHOUT_PROMS || !AltoIIDisks::present("diag.dsk");
static const int  R_COUNT           = 32;
static const int  S_BANKS           = 8;
static const int  TRUE_MEMORY_WORDS = 0177000;

static void addState(FNV1a& hash, Processor& processor) {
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

static unsigned int stateHash(Processor& processor) {
  FNV1a hash;
  addState(hash, processor);
  return hash.hash();
}

static unsigned int sHash(Processor& processor) {
  FNV1a hash;
  for (int bank = 0; bank < S_BANKS; bank++) {
    for (int rsel = 0; rsel < R_COUNT; rsel++) {
      hash.addWord16(processor.registers().s(bank, rsel));
    }
  }
  return hash.hash();
}

static unsigned int memoryHash(const MainMemory& mainMemory) {
  FNV1a hash;
  for (int address = 0; address < TRUE_MEMORY_WORDS; address++) {
    hash.addWord16(mainMemory.read(address));
  }
  return hash.hash();
}

TEST_CASE("Alto II disk pack images: the tests that need them run only when they are in resources/") {
  if (!AltoIIDisks::present("xmsmall.dsk") || !AltoIIDisks::present("diag.dsk")) {
    MESSAGE("no xmsmall.dsk or diag.dsk in " << AltoIIDisks::folder() << ": their tests are skipped (ALTOALAN_RESOURCES names another resources folder)");
  }
}

static void checkBootUntilUnemulated(const char* disk, int cycles, int unemulatedAddress, unsigned int contrAltoTrace, unsigned int contrAltoFinal, unsigned int contrAltoMemory, unsigned int contrAltoS) {
  const PROMImageFiles      proms(AltoIIPROMs::folder());
  const MicroInstructionROM rom(&proms);
  const ConstantROM         constants(&proms);
  const DiskPackFile        pack(AltoIIDisks::path(disk));
  IdleKeyboardIOAreaFake    devices;
  AltoII                    alto(&rom, &constants, &devices);
  FNV1a                     trace;
  alto.loadPack(0, &pack);
  for (int cycle = 0; cycle < cycles; cycle++) {
    addState(trace, alto.processor());
    alto.cycle();
  }
  addState(trace, alto.processor());
  CHECK(trace.hash() == contrAltoTrace);
  CHECK(stateHash(alto.processor()) == contrAltoFinal);
  CHECK(memoryHash(alto.mainMemory()) == contrAltoMemory);
  CHECK(sHash(alto.processor()) == contrAltoS);
  CHECK(alto.processor().onDeckAddress() == unemulatedAddress);
  CHECK_THROWS_AS(alto.cycle(), std::logic_error);
  CHECK(stateHash(alto.processor()) == contrAltoFinal);
}

TEST_CASE("Alto II disk boot from xmsmall.dsk in drive 0: 9199288 microcycles from reset match ContrAlto 2's, cycle by cycle, S registers included, until the emulator's first MAGIC (F2 11B at 174B, L MRSH 1 in the CYCLE instruction), which is not emulated yet, stops the run (ContrAlto run with every task but the emulator and the disk tasks blocked)" * doctest::skip(WITHOUT_XMSMALL)) {
  checkBootUntilUnemulated("xmsmall.dsk", 9199288, 0174, 0x6FA463B4u, 0xBABD1536u, 0x0FA12857u, 0x170CA49Au);
}

TEST_CASE("Alto II disk boot from diag.dsk in drive 0: 9199299 microcycles from reset match ContrAlto 2's, cycle by cycle, S registers included, until the emulator's first MAGIC stops the run" * doctest::skip(WITHOUT_DIAG)) {
  checkBootUntilUnemulated("diag.dsk", 9199299, 0174, 0xE4C1D520u, 0xE6492B34u, 0xE3373EACu, 0x170CA49Au);
}

TEST_CASE("Alto II with no pack in its drives: 300000 microcycles from reset match ContrAlto 2's, the boot microcode waiting on a drive that is not ready" * doctest::skip(WITHOUT_PROMS)) {
  const int                 cycles          = 300000;
  const unsigned int        contrAltoTrace  = 0x87D3378Du;
  const unsigned int        contrAltoFinal  = 0x0A140EA0u;
  const unsigned int        contrAltoMemory = 0xB9250232u;
  const PROMImageFiles      proms(AltoIIPROMs::folder());
  const MicroInstructionROM rom(&proms);
  const ConstantROM         constants(&proms);
  IdleKeyboardIOAreaFake    devices;
  AltoII                    alto(&rom, &constants, &devices);
  FNV1a                     trace;
  for (int cycle = 0; cycle < cycles; cycle++) {
    addState(trace, alto.processor());
    alto.cycle();
  }
  CHECK(trace.hash() == contrAltoTrace);
  CHECK(stateHash(alto.processor()) == contrAltoFinal);
  CHECK(memoryHash(alto.mainMemory()) == contrAltoMemory);
}
