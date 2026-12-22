#include "doctest.h"

#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/AltoIPROMs.hpp"
#include "acceptance/AltoSystemRig.hpp"
#include "disk/DiskUnit.hpp"
#include "fakes/TridentBoard.hpp"
#include "files/DiskPackFile.hpp"
#include "memory/MainMemory.hpp"
#include "microcode/Task.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoIIXMSystem.hpp"
#include "system/AltoISystem.hpp"
#include "system/AltoSystem.hpp"


TEST_SUITE_BEGIN("acceptance");

static const AltoISystem    ALTO_I;
static const AltoIIXMSystem ALTO_II_XM;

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

static unsigned short versAfterBoot(const AltoSystem* system) {
  DiskPackFile  pack(AltoIIDisks::path("music.dsk"));
  AltoSystemRig rig(system, TridentBoard::NONE);
  AltoHardware& alto = *rig.machine();
  alto.loadPack(DiskUnit::DP0, &pack);
  run(alto, BOOT_CYCLES);
  for (int word = 0; word < PROGRAM_WORDS; word++) {
    rig.mainMemory()->write(PROGRAM + word, VERS_PROGRAM[word], Task::EMULATOR, false);
  }
  rig.mainMemory()->write(RESULT, NOT_STORED, Task::EMULATOR, false);
  for (int attempt = 0; attempt < TRIES && result(alto) == NOT_STORED; attempt++) {
    alto.loadableRegisters().loadR(PC, PROGRAM);
    run(alto, TRY_CYCLES);
  }
  return result(alto);
}

TEST_CASE("Alto I VERS loads AC0 with 000001, \"engineering number 0, microcode version 1\" as manual appendix G says of Alto I version 23, where the Alto II XM's AltoIICode3 gives 030003: the v23 microcode answers to a loop of VERS and STA 0 that the emulator jumps to once music.dsk has booted to the OS date prompt" * doctest::skip(WITHOUT_MUSIC)) {
  const unsigned short altoIVersion    = 0000001;
  const unsigned short altoIIXMVersion = 0030003;
  CHECK(versAfterBoot(&ALTO_I) == altoIVersion);
  CHECK(versAfterBoot(&ALTO_II_XM) == altoIIXMVersion);
}

TEST_SUITE_END();
