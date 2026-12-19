#include "doctest.h"

#include "acceptance/AltoFonts.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIHashes.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/NewDispatchPROMFile.hpp"
#include "activity/CountingDiskPack.hpp"
#include "activity/DiskActivity.hpp"
#include "audio/AudioDAC.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "cpu/Processor.hpp"
#include "disk/DiskPack.hpp"
#include "disk/DiskRecord.hpp"
#include "disk/DiskUnit.hpp"
#include "display/FrameBuffer.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"
#include "hashing/FNV1a.hpp"
#include "input/InputDevices.hpp"
#include "memory/XMMainMemory.hpp"
#include "progress/CycleProgress.hpp"
#include "progress/SteadyClock.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"
#include "screen/ScreenText.hpp"
#include "system/AltoII.hpp"
#include "words/Word16.hpp"

#include <iostream>


TEST_SUITE_BEGIN("acceptance");

static const bool WITHOUT_PROMS   = !AltoIIPROMs::present();
static const bool WITHOUT_XMSMALL = WITHOUT_PROMS || !AltoIIDisks::present("xmsmall.dsk");
static const bool WITHOUT_DIAG    = WITHOUT_PROMS || !AltoIIDisks::present("diag.dsk");
static const bool WITHOUT_GAMES   = WITHOUT_XMSMALL || !AltoIIDisks::present("games.dsk");
static const bool WITHOUT_FONTS   = !AltoFonts::present();

TEST_CASE("Alto II disk pack images: the tests that need them run only when they are in resources/") {
  if (!AltoIIDisks::present("xmsmall.dsk") || !AltoIIDisks::present("diag.dsk")) {
    MESSAGE("no xmsmall.dsk or diag.dsk in " << AltoIIDisks::folder() << ": their tests are skipped (INTERIM_RESOURCES names another resources folder)");
  }
}

static void run(AltoII& alto, FNV1a& trace, int cycles) {
  SteadyClock   clock;
  CycleProgress progress(std::cout, clock, cycles, CycleProgress::TEN_MILLION);
  for (int cycle = 0; cycle < cycles; cycle++) {
    AltoIIHashes::addState(trace, alto.processor());
    alto.cycle();
    progress.cycled();
  }
}

static void run(AltoII& alto, int cycles) {
  SteadyClock   clock;
  CycleProgress progress(std::cout, clock, cycles, CycleProgress::TEN_MILLION);
  for (int cycle = 0; cycle < cycles; cycle++) {
    alto.cycle();
    progress.cycled();
  }
}

class PackBoot {
private:
  const PROMImageFiles      _proms;
  const MicroInstructionROM _rom;
  const ConstantROM         _constants;
  const NewDispatchPROMFile _dispatch;
  DiskPackFile              _pack;
  DiskActivity              _activity;
  CountingDiskPack          _countingPack;
  InputDevices              _devices;
  AudioDAC                  _dac;
  XMMainMemory              _mainMemory;
  AltoII                    _alto;

public:
  explicit PackBoot(const char* disk) :
    _proms(AltoIIPROMs::folder()),
    _rom(&_proms),
    _constants(&_proms),
    _dispatch(),
    _pack(AltoIIDisks::path(disk)),
    _activity(),
    _countingPack(&_pack, &_activity),
    _devices(),
    _dac(&_devices),
    _mainMemory(&_dac),
    _alto(&_rom, &_constants, &_mainMemory, AltoII::DEFAULT_HOST_ADDRESS)
  {
    _alto.configureDispatchPROM(_dispatch.prom());
    _alto.loadPack(DiskUnit::DP0, &_countingPack);
    _alto.connectMouse(_devices.mouse());
  }

  void loadPack(DiskUnit unit, DiskPack* pack) {
    _alto.loadPack(unit, pack);
  }

  void run(int cycles) {
    ::run(_alto, cycles);
  }

  const DiskActivity& activity() const {
    return _activity;
  }

  const FrameBuffer& frameBuffer() const {
    return _alto.frameBuffer();
  }

};

static void checkState(AltoII& alto, const XMMainMemory& mainMemory, FNV1a& trace, unsigned int contrAltoTrace, unsigned int contrAltoFinal, unsigned int contrAltoMemory, unsigned int contrAltoS) {
  AltoIIHashes::addState(trace, alto.processor());
  CHECK(trace.hash() == contrAltoTrace);
  CHECK(AltoIIHashes::state(alto.processor()) == contrAltoFinal);
  CHECK(AltoIIHashes::memory(mainMemory) == contrAltoMemory);
  CHECK(AltoIIHashes::s(alto.processor()) == contrAltoS);
}

static void checkRun(AltoII& alto, const XMMainMemory& mainMemory, int cycles, unsigned int contrAltoTrace, unsigned int contrAltoFinal, unsigned int contrAltoMemory, unsigned int contrAltoS) {
  FNV1a trace;
  run(alto, trace, cycles);
  checkState(alto, mainMemory, trace, contrAltoTrace, contrAltoFinal, contrAltoMemory, contrAltoS);
}

static void checkBoot(const char* disk, int cycles, unsigned int contrAltoTrace, unsigned int contrAltoFinal, unsigned int contrAltoMemory, unsigned int contrAltoS) {
  const PROMImageFiles      proms(AltoIIPROMs::folder());
  const MicroInstructionROM rom(&proms);
  const ConstantROM         constants(&proms);
  const NewDispatchPROMFile dispatch;
  DiskPackFile              pack(AltoIIDisks::path(disk));
  InputDevices              devices;
  AudioDAC                  dac(&devices);
  XMMainMemory              mainMemory(&dac);
  AltoII                    alto(&rom, &constants, &mainMemory, AltoII::DEFAULT_HOST_ADDRESS);
  alto.configureDispatchPROM(dispatch.prom());
  alto.loadPack(DiskUnit::DP0, &pack);
  alto.connectMouse(devices.mouse());
  checkRun(alto, mainMemory, cycles, contrAltoTrace, contrAltoFinal, contrAltoMemory, contrAltoS);
}

TEST_CASE("Alto II disk boot from xmsmall.dsk in drive 0, the display running: by microcycle 40000000 the Operating System has written to the pack and its Executive shows, in Gacha12, the banner \"Alto Executive/12\", \"OS Version 18/16\" and the host address the Ethernet interface gives with no network, \"#42#\"" * doctest::skip(WITHOUT_XMSMALL || WITHOUT_FONTS)) {
  const int    cycles  = 40000000;
  const ALFont gacha12 = ALFontFile::read(AltoFonts::gacha12VeryThin());
  PackBoot     boot("xmsmall.dsk");
  boot.run(cycles);
  const ScreenText screen(boot.frameBuffer(), gacha12);
  CHECK(screen.shows("Alto Executive/12"));
  CHECK(screen.shows("OS Version 18/16"));
  CHECK(screen.shows("#42#"));
  CHECK(boot.activity().wordsWritten() > 0);
}

TEST_CASE("Alto II disk boot from xmsmall.dsk in drive 0 with games.dsk in drive 1, the display running: by microcycle 40000000 the Operating System has found drive 1 ready and read from its pack, writing nothing to it, and its Executive shows its banner, \"Alto Executive/12\"" * doctest::skip(WITHOUT_GAMES || WITHOUT_FONTS)) {
  const int        cycles  = 40000000;
  const ALFont     gacha12 = ALFontFile::read(AltoFonts::gacha12VeryThin());
  DiskPackFile     games(AltoIIDisks::path("games.dsk"));
  DiskActivity     drive1;
  CountingDiskPack countingGames(&games, &drive1);
  PackBoot         boot("xmsmall.dsk");
  boot.loadPack(DiskUnit::DP1, &countingGames);
  boot.run(cycles);
  CHECK(drive1.wordsRead() > 0);
  CHECK(drive1.wordsWritten() == 0);
  CHECK(ScreenText(boot.frameBuffer(), gacha12).shows("Alto Executive/12"));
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
static const unsigned short S_4_TO_7     = 07400;
static const unsigned short COMPLETION   = 03;
static const unsigned short GOOD         = 0;

static unsigned short diskAddress(DiskUnit unit, int cylinder, int head, int sector) {
  const int drive = unit == DiskUnit::DP1 ? 1 : 0;
  return Word16::fromInt((sector << 12) | (cylinder << 3) | (head << 2) | (drive << 1));
}

static void storeRead(XMMainMemory& memory, int kcb, int next, unsigned short address, int header) {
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

static void checkData(const XMMainMemory& memory, int header, const DiskPack& pack, int cylinder, int head, int sector) {
  for (int word = 0; word < DATA_WORDS; word++) {
    CHECK(memory.read(header + DATA_OFFSET + word) == pack.read(cylinder, head, sector, DiskRecord::DATA, word));
  }
}

TEST_CASE("Alto II reads DP1, then DP0, through a chain of two disk command blocks stored in memory once xmsmall.dsk has booted with games.dsk in drive 1: within 1000000 microcycles the disk task has taken the chain from KBLK, posted each block's status with S 4-7 set and a good completion code, and memory holds the two sectors' data, as the packs have it" * doctest::skip(WITHOUT_GAMES)) {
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
  const NewDispatchPROMFile dispatch;
  DiskPackFile              pack0(AltoIIDisks::path("xmsmall.dsk"));
  DiskPackFile              pack1(AltoIIDisks::path("games.dsk"));
  InputDevices              devices;
  AudioDAC                  dac(&devices);
  XMMainMemory              mainMemory(&dac);
  AltoII                    alto(&rom, &constants, &mainMemory, AltoII::DEFAULT_HOST_ADDRESS);
  alto.configureDispatchPROM(dispatch.prom());
  alto.loadPack(DiskUnit::DP0, &pack0);
  alto.loadPack(DiskUnit::DP1, &pack1);
  alto.connectMouse(devices.mouse());
  run(alto, bootCycles);
  storeRead(mainMemory, dp1KCB, dp0KCB, diskAddress(DiskUnit::DP1, dp1Cylinder, dp1Head, dp1Sector), dp1Header);
  storeRead(mainMemory, dp0KCB, noNext, diskAddress(DiskUnit::DP0, dp0Cylinder, dp0Head, dp0Sector), dp0Header);
  mainMemory.write(KBLK, Word16::fromInt(dp1KCB));
  run(alto, readCycles);
  CHECK(mainMemory.read(KBLK) == noNext);
  CHECK((mainMemory.read(dp1KCB + KCB_STATUS) & S_4_TO_7) == S_4_TO_7);
  CHECK((mainMemory.read(dp1KCB + KCB_STATUS) & COMPLETION) == GOOD);
  CHECK((mainMemory.read(dp0KCB + KCB_STATUS) & S_4_TO_7) == S_4_TO_7);
  CHECK((mainMemory.read(dp0KCB + KCB_STATUS) & COMPLETION) == GOOD);
  checkData(mainMemory, dp1Header, pack1, dp1Cylinder, dp1Head, dp1Sector);
  checkData(mainMemory, dp0Header, pack0, dp0Cylinder, dp0Head, dp0Sector);
}

TEST_CASE("Alto II disk boot from diag.dsk in drive 0, the display running: 40000000 microcycles from reset match ContrAlto 2's, cycle by cycle, S registers, disk writes and the Ethernet task with no network included" * doctest::skip(WITHOUT_DIAG)) {
  checkBoot("diag.dsk", 40000000, 0x272BD98Bu, 0x9F025227u, 0xDD0BAD25u, 0xC4560C2Au);
}

TEST_CASE("Alto II with no pack in its drives, the display running: 300000 microcycles from reset match ContrAlto 2's, the boot microcode waiting on a drive that is not ready" * doctest::skip(WITHOUT_PROMS)) {
  const int                 cycles          = 300000;
  const unsigned int        contrAltoTrace  = 0x6770EF46u;
  const unsigned int        contrAltoFinal  = 0x5CBE6518u;
  const unsigned int        contrAltoMemory = 0x6993C5B1u;
  const PROMImageFiles      proms(AltoIIPROMs::folder());
  const MicroInstructionROM rom(&proms);
  const ConstantROM         constants(&proms);
  const NewDispatchPROMFile dispatch;
  InputDevices              devices;
  AudioDAC                  dac(&devices);
  XMMainMemory              mainMemory(&dac);
  AltoII                    alto(&rom, &constants, &mainMemory, AltoII::DEFAULT_HOST_ADDRESS);
  FNV1a                     trace;
  alto.configureDispatchPROM(dispatch.prom());
  alto.connectMouse(devices.mouse());
  for (int cycle = 0; cycle < cycles; cycle++) {
    AltoIIHashes::addState(trace, alto.processor());
    alto.cycle();
  }
  CHECK(trace.hash() == contrAltoTrace);
  CHECK(AltoIIHashes::state(alto.processor()) == contrAltoFinal);
  CHECK(AltoIIHashes::memory(mainMemory) == contrAltoMemory);
}

TEST_SUITE_END();
