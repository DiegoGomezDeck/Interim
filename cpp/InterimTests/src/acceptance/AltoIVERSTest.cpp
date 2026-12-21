#include "doctest.h"

#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/AltoIPROMs.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/DispatchPROM.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "disk/DiskUnit.hpp"
#include "files/DiskPackFile.hpp"
#include "files/ROMFolderPROMs.hpp"
#include "input/InputDevices.hpp"
#include "memory/AltoIMainMemory.hpp"
#include "memory/MainMemory.hpp"
#include "memory/XMMainMemory.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoIIXMSystem.hpp"
#include "system/AltoISystem.hpp"


TEST_SUITE_BEGIN("acceptance");

static const AltoISystem          ALTO_I;
static const AltoIIXMSystem       ALTO_II_XM;
static const OneKRAMConfiguration ONE_K_RAM;

static const bool           WITHOUT_MUSIC  = !AltoIPROMs::present() || !AltoIIPROMs::present() || !AltoIIDisks::present("music.dsk");
static const int            BOOT_CYCLES    = 30000000;
static const int            TRY_CYCLES     = 10000;
static const int            TRIES          = 100;
static const int            PC             = 6;
static const int            PROGRAM        = 0171400;
static const int            PROGRAM_WORDS  = 3;
static const int            RESULT         = PROGRAM + PROGRAM_WORDS;
static const unsigned short NOT_STORED     = 0177777;
static const unsigned short VERS           = 061014;
static const unsigned short STA_0_RESULT   = 040402;
static const unsigned short JMP_VERS       = 0776;

static const unsigned short VERS_PROGRAM[PROGRAM_WORDS] = {
  VERS,
  STA_0_RESULT,
  JMP_VERS
};

static void run(AltoHardware& alto, int cycles) {
  for (int cycle = 0; cycle < cycles; cycle++) {
    alto.cycle();
  }
}

static unsigned short result(const AltoHardware& alto) {
  return alto.mainMemory().read(RESULT, Task::EMULATOR, false);
}

static unsigned short versAfterBoot(AltoHardware& alto, MainMemory& mainMemory) {
  DiskPackFile pack(AltoIIDisks::path("music.dsk"));
  InputDevices devices;
  alto.loadPack(DiskUnit::DP0, &pack);
  alto.connectMouse(devices.mouse());
  run(alto, BOOT_CYCLES);
  for (int word = 0; word < PROGRAM_WORDS; word++) {
    mainMemory.write(PROGRAM + word, VERS_PROGRAM[word], Task::EMULATOR, false);
  }
  mainMemory.write(RESULT, NOT_STORED, Task::EMULATOR, false);
  for (int attempt = 0; attempt < TRIES && result(alto) == NOT_STORED; attempt++) {
    alto.loadableRegisters().loadR(PC, PROGRAM);
    run(alto, TRY_CYCLES);
  }
  return result(alto);
}

TEST_CASE("Alto I VERS loads AC0 with 000001, \"engineering number 0, microcode version 1\" as manual appendix G says of Alto I version 23, where the Alto II XM's AltoIICode3 gives 030003: the v23 microcode answers to a loop of VERS and STA 0 that the emulator jumps to once music.dsk has booted to the OS date prompt" * doctest::skip(WITHOUT_MUSIC)) {
  const unsigned short      altoIVersion    = 0000001;
  const unsigned short      altoIIXMVersion = 0030003;
  const ROMFolderPROMs      altoIPROMImages(AltoIIPROMs::dispatchFolder(), ALTO_I.promFolder());
  const ROMFolderPROMs      altoIIPROMImages(AltoIIPROMs::dispatchFolder(), ALTO_II_XM.promFolder());
  const MicroInstructionROM altoIROM(&altoIPROMImages, &ALTO_I.microcodePROMs());
  const ConstantROM         altoIConstants(&altoIPROMImages, &ALTO_I.constantPROMs());
  const DispatchPROM        altoIDispatch(&altoIPROMImages, &ALTO_I.dispatchPROMChip());
  const MicroInstructionROM altoIIROM(&altoIIPROMImages);
  const ConstantROM         altoIIConstants(&altoIIPROMImages);
  const DispatchPROM        altoIIDispatch(&altoIIPROMImages, &ALTO_II_XM.dispatchPROMChip());
  InputDevices              devices;
  AltoIMainMemory           altoIMainMemory(&devices);
  XMMainMemory              altoIIMainMemory(&devices);
  AltoHardware              altoI(&altoIROM, &altoIConstants, &altoIMainMemory, &ALTO_I.systemType(), &ONE_K_RAM, &altoIDispatch, AltoHardware::DEFAULT_HOST_ADDRESS);
  AltoHardware              altoIIXM(&altoIIROM, &altoIIConstants, &altoIIMainMemory, &ALTO_II_XM.systemType(), &ONE_K_RAM, &altoIIDispatch, AltoHardware::DEFAULT_HOST_ADDRESS);
  CHECK(versAfterBoot(altoI, altoIMainMemory) == altoIVersion);
  CHECK(versAfterBoot(altoIIXM, altoIIMainMemory) == altoIIXMVersion);
}

TEST_SUITE_END();
