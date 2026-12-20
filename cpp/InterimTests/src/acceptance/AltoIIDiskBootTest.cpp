#include "doctest.h"

#include "acceptance/AltoFonts.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/NewDispatchPROMFile.hpp"
#include "activity/CountingDiskPack.hpp"
#include "activity/DiskActivity.hpp"
#include "audio/AudioDAC.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "cpu/Processor.hpp"
#include "disk/DiskPack.hpp"
#include "disk/DiskRecord.hpp"
#include "disk/DiskUnit.hpp"
#include "display/FrameBuffer.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"
#include "input/InputDevices.hpp"
#include "memory/XMMainMemory.hpp"
#include "microcode/Task.hpp"
#include "progress/CycleProgress.hpp"
#include "progress/SteadyClock.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"
#include "screen/ScreenText.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoIIXMSystemType.hpp"
#include "words/Word16.hpp"

#include <iostream>


TEST_SUITE_BEGIN("acceptance");

static const AltoIIXMSystemType   ALTO_II_XM;
static const OneKRAMConfiguration ONE_K_RAM;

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

static void run(AltoHardware& alto, int cycles) {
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
  AltoHardware              _alto;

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
    _alto(&_rom, &_constants, &_mainMemory, &ALTO_II_XM, &ONE_K_RAM, _dispatch.prom(), AltoHardware::DEFAULT_HOST_ADDRESS)
  {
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

TEST_CASE("Alto II disk boot from xmsmall.dsk in drive 0 with games.dsk in drive 1, the display running: by microcycle 50000000 the Operating System has found drive 1 ready and read from its pack, writing nothing to it, and its Executive shows its banner, \"Alto Executive/12\"" * doctest::skip(WITHOUT_GAMES || WITHOUT_FONTS)) {
  const int        cycles  = 50000000;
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

static void runUntilKSECBlocks(AltoHardware& alto) {
  while (alto.processor().hasWakeup(Task::KSEC)) {
    alto.cycle();
  }
}

static void checkData(const XMMainMemory& memory, int header, const DiskPack& pack, int cylinder, int head, int sector) {
  for (int word = 0; word < DATA_WORDS; word++) {
    CHECK(memory.read(header + DATA_OFFSET + word) == pack.read(cylinder, head, sector, DiskRecord::DATA, word));
  }
}

TEST_CASE("Alto II reads DP1, then DP0, through a chain of two disk command blocks stored in memory once xmsmall.dsk has booted with games.dsk in drive 1 and KSEC has BLOCKed, as KSEC writes back to KBLK the pointer GETCOM read from it before it BLOCKs (AltoIICode3.mu GETCOM, GCOM2): within 1000000 microcycles the disk task has taken the chain from KBLK, posted each block's status with S 4-7 set and a good completion code, and memory holds the two sectors' data, as the packs have it" * doctest::skip(WITHOUT_GAMES)) {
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
  AltoHardware              alto(&rom, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, dispatch.prom(), AltoHardware::DEFAULT_HOST_ADDRESS);
  alto.loadPack(DiskUnit::DP0, &pack0);
  alto.loadPack(DiskUnit::DP1, &pack1);
  alto.connectMouse(devices.mouse());
  run(alto, bootCycles);
  runUntilKSECBlocks(alto);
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

TEST_CASE("Alto II disk boot from diag.dsk in drive 0, the display running: by microcycle 75000000 the Operating System has written to the pack and its Executive shows, in Gacha12, the banner \"Alto Executive/12\" and \"OS Version 20/16\" and the warning of diag.dsk's USER.CM, \"This USER.CM has NON-STANDARD parameters!\"" * doctest::skip(WITHOUT_DIAG || WITHOUT_FONTS)) {
  const int    cycles  = 75000000;
  const ALFont gacha12 = ALFontFile::read(AltoFonts::gacha12VeryThin());
  PackBoot     boot("diag.dsk");
  boot.run(cycles);
  const ScreenText screen(boot.frameBuffer(), gacha12);
  CHECK(screen.shows("Alto Executive/12"));
  CHECK(screen.shows("OS Version 20/16"));
  CHECK(screen.shows("This USER.CM has NON-STANDARD parameters!"));
  CHECK(boot.activity().wordsWritten() > 0);
}

TEST_CASE("Alto II with no pack in its drives, the display running: by microcycle 300000 the disk sector task has taken the boot microcode's disk command block at 1 from KBLK and posted its status there with S 4-7 set, NOTRDY and a hardware error completion code, and the emulator loops on location 1, still holding the JMP 1 that the boot sector's data, read to 1, would replace (AltoIICode3.mu NOVEM, KSEC)" * doctest::skip(WITHOUT_PROMS)) {
  const int                 cycles        = 300000;
  const int                 loopingCycles = 100000;
  const int                 pc            = 6;
  const int                 bootKCB       = 1;
  const int                 bootLoop      = 1;
  const unsigned short      jmp1          = 1;
  const unsigned short      notrdy        = 040;
  const unsigned short      hardwareError = 1;
  const PROMImageFiles      proms(AltoIIPROMs::folder());
  const MicroInstructionROM rom(&proms);
  const ConstantROM         constants(&proms);
  const NewDispatchPROMFile dispatch;
  InputDevices              devices;
  AudioDAC                  dac(&devices);
  XMMainMemory              mainMemory(&dac);
  AltoHardware              alto(&rom, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, dispatch.prom(), AltoHardware::DEFAULT_HOST_ADDRESS);
  int                       cyclesAway    = 0;
  alto.connectMouse(devices.mouse());
  run(alto, cycles - loopingCycles);
  for (int cycle = 0; cycle < loopingCycles; cycle++) {
    const unsigned short address = alto.processor().registers().r(pc);
    cyclesAway += address == bootLoop || address == bootLoop + 1 ? 0 : 1;
    alto.cycle();
  }
  const unsigned short status = mainMemory.read(bootKCB + KCB_STATUS);
  CHECK(mainMemory.read(KBLK) == 0);
  CHECK((status & S_4_TO_7) == S_4_TO_7);
  CHECK((status & notrdy) == notrdy);
  CHECK((status & COMPLETION) == hardwareError);
  CHECK(mainMemory.read(bootLoop) == jmp1);
  CHECK(cyclesAway == 0);
}

TEST_SUITE_END();
