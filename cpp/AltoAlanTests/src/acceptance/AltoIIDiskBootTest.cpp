#include "doctest.h"

#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "cpu/Processor.hpp"
#include "disk/DiskPack.hpp"
#include "disk/DiskRecord.hpp"
#include "disk/DiskUnit.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"
#include "hashing/FNV1a.hpp"
#include "input/InputDevices.hpp"
#include "memory/MainMemory.hpp"
#include "progress/CycleProgress.hpp"
#include "progress/SteadyClock.hpp"
#include "system/AltoII.hpp"
#include "words/Word16.hpp"

#include <iostream>



static const bool WITHOUT_PROMS     = !AltoIIPROMs::present();
static const bool WITHOUT_XMSMALL   = WITHOUT_PROMS || !AltoIIDisks::present("xmsmall.dsk");
static const bool WITHOUT_DIAG      = WITHOUT_PROMS || !AltoIIDisks::present("diag.dsk");
static const bool WITHOUT_GAMES     = WITHOUT_XMSMALL || !AltoIIDisks::present("games.dsk");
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

static void run(AltoII& alto, FNV1a& trace, int cycles) {
  SteadyClock   clock;
  CycleProgress progress(std::cout, clock, cycles, CycleProgress::TEN_MILLION);
  for (int cycle = 0; cycle < cycles; cycle++) {
    addState(trace, alto.processor());
    alto.cycle();
    progress.cycled();
  }
}

static void checkState(AltoII& alto, FNV1a& trace, unsigned int contrAltoTrace, unsigned int contrAltoFinal, unsigned int contrAltoMemory, unsigned int contrAltoS) {
  addState(trace, alto.processor());
  CHECK(trace.hash() == contrAltoTrace);
  CHECK(stateHash(alto.processor()) == contrAltoFinal);
  CHECK(memoryHash(alto.mainMemory()) == contrAltoMemory);
  CHECK(sHash(alto.processor()) == contrAltoS);
}

static void checkRun(AltoII& alto, int cycles, unsigned int contrAltoTrace, unsigned int contrAltoFinal, unsigned int contrAltoMemory, unsigned int contrAltoS) {
  FNV1a trace;
  run(alto, trace, cycles);
  checkState(alto, trace, contrAltoTrace, contrAltoFinal, contrAltoMemory, contrAltoS);
}

static void checkBoot(const char* disk, int cycles, unsigned int contrAltoTrace, unsigned int contrAltoFinal, unsigned int contrAltoMemory, unsigned int contrAltoS) {
  const PROMImageFiles      proms(AltoIIPROMs::folder());
  const MicroInstructionROM rom(&proms);
  const ConstantROM         constants(&proms);
  DiskPackFile              pack(AltoIIDisks::path(disk));
  InputDevices              devices;
  AltoII                    alto(&rom, &constants, &devices);
  alto.loadPack(DiskUnit::DP0, &pack);
  alto.connectMouse(devices.mouse());
  checkRun(alto, cycles, contrAltoTrace, contrAltoFinal, contrAltoMemory, contrAltoS);
}

TEST_CASE("Alto II disk boot from xmsmall.dsk in drive 0, the display running: 40000000 microcycles from reset match ContrAlto 2's, cycle by cycle, S registers, disk writes and the Ethernet task with no network included, the Executive's banner in memory" * doctest::skip(WITHOUT_XMSMALL)) {
  checkBoot("xmsmall.dsk", 40000000, 0xC8BBEE16u, 0x74D53EEFu, 0x0F093071u, 0xC4560C2Au);
}

TEST_CASE("Alto II disk boot from xmsmall.dsk in drive 0 with games.dsk in drive 1, the display running: 40000000 microcycles from reset match ContrAlto 2's, cycle by cycle, the Operating System finding drive 1 ready at cycle 18256029" * doctest::skip(WITHOUT_GAMES)) {
  const PROMImageFiles      proms(AltoIIPROMs::folder());
  const MicroInstructionROM rom(&proms);
  const ConstantROM         constants(&proms);
  DiskPackFile              pack0(AltoIIDisks::path("xmsmall.dsk"));
  DiskPackFile              pack1(AltoIIDisks::path("games.dsk"));
  InputDevices              devices;
  AltoII                    alto(&rom, &constants, &devices);
  alto.loadPack(DiskUnit::DP0, &pack0);
  alto.loadPack(DiskUnit::DP1, &pack1);
  alto.connectMouse(devices.mouse());
  checkRun(alto, 40000000, 0xDEBC7A8Bu, 0x74D53EEFu, 0x0F093071u, 0xC4560C2Au);
}

static const int            KBLK         = 0521;
static const int            KCB_STATUS   = 1;
static const int            KCB_COMMAND  = 2;
static const int            KCB_HEADER   = 3;
static const int            KCB_LABEL    = 4;
static const int            KCB_DATA     = 5;
static const int            KCB_ADDRESS  = 011;
static const int            KCB_WORDS    = 012;
static const int            LABEL_OFFSET = 010;
static const int            DATA_OFFSET  = 0100;
static const int            DATA_WORDS   = 256;
static const unsigned short READ_ALL     = 044000;
static const unsigned short COMPLETION   = 03;

static unsigned short diskAddress(DiskUnit unit, int cylinder, int head, int sector) {
  const int drive = unit == DiskUnit::DP1 ? 1 : 0;
  return Word16::fromInt((sector << 12) | (cylinder << 3) | (head << 2) | (drive << 1));
}

static void storeRead(MainMemory& memory, int kcb, int next, unsigned short address, int header) {
  for (int word = 0; word < KCB_WORDS; word++) {
    memory.write(kcb + word, 0);
  }
  memory.write(kcb, Word16::fromInt(next));
  memory.write(kcb + KCB_COMMAND, READ_ALL);
  memory.write(kcb + KCB_HEADER, Word16::fromInt(header));
  memory.write(kcb + KCB_LABEL, Word16::fromInt(header + LABEL_OFFSET));
  memory.write(kcb + KCB_DATA, Word16::fromInt(header + DATA_OFFSET));
  memory.write(kcb + KCB_ADDRESS, address);
}

static void checkData(const MainMemory& memory, int header, const DiskPack& pack, int cylinder, int head, int sector) {
  for (int word = 0; word < DATA_WORDS; word++) {
    CHECK(memory.read(header + DATA_OFFSET + word) == pack.read(cylinder, head, sector, DiskRecord::DATA, word));
  }
}

TEST_CASE("Alto II reads DP1, then DP0, through a chain of two disk command blocks stored in memory once xmsmall.dsk has booted with games.dsk in drive 1: 61000000 microcycles match ContrAlto 2's, cycle by cycle, and memory holds the two sectors' data" * doctest::skip(WITHOUT_GAMES)) {
  const int                 bootCycles  = 60000000;
  const int                 readCycles  = 1000000;
  const int                 dp1KCB      = 0170000;
  const int                 dp0KCB      = 0170020;
  const int                 dp1Header   = 0170100;
  const int                 dp0Header   = 0171000;
  const int                 noNext      = 0;
  const int                 dp1Cylinder = 3;
  const int                 dp1Head     = 1;
  const int                 dp1Sector   = 5;
  const int                 dp0Cylinder = 7;
  const int                 dp0Head     = 0;
  const int                 dp0Sector   = 2;
  const PROMImageFiles      proms(AltoIIPROMs::folder());
  const MicroInstructionROM rom(&proms);
  const ConstantROM         constants(&proms);
  DiskPackFile              pack0(AltoIIDisks::path("xmsmall.dsk"));
  DiskPackFile              pack1(AltoIIDisks::path("games.dsk"));
  InputDevices              devices;
  AltoII                    alto(&rom, &constants, &devices);
  FNV1a                     trace;
  alto.loadPack(DiskUnit::DP0, &pack0);
  alto.loadPack(DiskUnit::DP1, &pack1);
  alto.connectMouse(devices.mouse());
  run(alto, trace, bootCycles);
  storeRead(alto.mainMemory(), dp1KCB, dp0KCB, diskAddress(DiskUnit::DP1, dp1Cylinder, dp1Head, dp1Sector), dp1Header);
  storeRead(alto.mainMemory(), dp0KCB, noNext, diskAddress(DiskUnit::DP0, dp0Cylinder, dp0Head, dp0Sector), dp0Header);
  alto.mainMemory().write(KBLK, Word16::fromInt(dp1KCB));
  run(alto, trace, readCycles);
  checkState(alto, trace, 0xD07F1077u, 0xF98508EDu, 0x0B5A130Bu, 0xE2CEEDE2u);
  CHECK((alto.mainMemory().read(dp1KCB + KCB_STATUS) & COMPLETION) == 0);
  CHECK((alto.mainMemory().read(dp0KCB + KCB_STATUS) & COMPLETION) == 0);
  checkData(alto.mainMemory(), dp1Header, pack1, dp1Cylinder, dp1Head, dp1Sector);
  checkData(alto.mainMemory(), dp0Header, pack0, dp0Cylinder, dp0Head, dp0Sector);
}

TEST_CASE("Alto II disk boot from diag.dsk in drive 0, the display running: 40000000 microcycles from reset match ContrAlto 2's, cycle by cycle, S registers, disk writes and the Ethernet task with no network included" * doctest::skip(WITHOUT_DIAG)) {
  checkBoot("diag.dsk", 40000000, 0x83A255A0u, 0xE0FE7A39u, 0x4BA1BD1Eu, 0xC4560C2Au);
}

TEST_CASE("Alto II with no pack in its drives, the display running: 300000 microcycles from reset match ContrAlto 2's, the boot microcode waiting on a drive that is not ready" * doctest::skip(WITHOUT_PROMS)) {
  const int                 cycles          = 300000;
  const unsigned int        contrAltoTrace  = 0x7748D965u;
  const unsigned int        contrAltoFinal  = 0x4C0962BAu;
  const unsigned int        contrAltoMemory = 0x6993C5B1u;
  const PROMImageFiles      proms(AltoIIPROMs::folder());
  const MicroInstructionROM rom(&proms);
  const ConstantROM         constants(&proms);
  InputDevices              devices;
  AltoII                    alto(&rom, &constants, &devices);
  FNV1a                     trace;
  alto.connectMouse(devices.mouse());
  for (int cycle = 0; cycle < cycles; cycle++) {
    addState(trace, alto.processor());
    alto.cycle();
  }
  CHECK(trace.hash() == contrAltoTrace);
  CHECK(stateHash(alto.processor()) == contrAltoFinal);
  CHECK(memoryHash(alto.mainMemory()) == contrAltoMemory);
}
