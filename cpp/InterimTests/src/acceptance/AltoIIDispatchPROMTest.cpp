#include "doctest.h"

#include "acceptance/AltoIIPROMs.hpp"
#include "cpu/DispatchPROM.hpp"
#include "cpu/NewDispatchPROMChip.hpp"
#include "cpu/OldDispatchPROMChip.hpp"
#include "files/PROMImageFiles.hpp"


TEST_SUITE_BEGIN("acceptance");

static const bool WITHOUT_PROMS   = !AltoIIPROMs::present();
static const int  IR_1_TO_7_COUNT = 0200;
static const int  IDISP_PAGE      = 0200;
static const int  RAMTRAP         = 016;

static int manualACSOURCE(int ir1To7) {
  const int ir1To2 = ir1To7 >> 5;
  const int ir3To7 = ir1To7 & 037;
  const int ir5    = (ir1To7 >> 2) & 1;
  if (ir1To2 != 3) {
    return ir5;
  }
  switch (ir3To7) {
    case 0:
      return 2;
    case 1:
      return 5;
    case 2:
      return 3;
    case 3:
      return 6;
    case 4:
      return 7;
    case 011:
    case 012:
      return 4;
    case 016:
      return 1;
    case 037:
      return 017;
    default:
      return RAMTRAP;
  }
}

static int manualIDISP(int ir1To7) {
  const int ir1To2 = ir1To7 >> 5;
  const int ir3To4 = (ir1To7 >> 3) & 3;
  const int ir4To7 = ir1To7 & 017;
  switch (ir1To2) {
    case 0:
      return ir3To4;
    case 1:
      return 4;
    case 2:
      return 5;
    default:
      break;
  }
  switch (ir4To7) {
    case 0:
      return 1;
    case 1:
      return 0;
    case 6:
      return 016;
    case 016:
      return 6;
    default:
      return ir4To7;
  }
}

TEST_CASE("ACSOURCE.NEW, the Alto I DP14 dump (alto_firmware DP14.BIN), dispatches ACSOURCE and IDISP for every IR[1-7] as the tables of manual 3.4 do" * doctest::skip(WITHOUT_PROMS)) {
  const PROMImageFiles      proms(AltoIIPROMs::dispatchFolder());
  const NewDispatchPROMChip chip;
  const DispatchPROM        dispatch(&proms, &chip);
  for (int ir1To7 = 0; ir1To7 < IR_1_TO_7_COUNT; ir1To7++) {
    CHECK(dispatch.read(ir1To7) == manualACSOURCE(ir1To7));
    CHECK(dispatch.read(IDISP_PAGE + ir1To7) == manualIDISP(ir1To7));
  }
}

TEST_CASE("ACSOURCE.OLD, the Alto II 2KCTL.U3 dump (alto_firmware AltoPROMs_20070612), dispatches as ACSOURCE.NEW but for ACSOURCE of IR[1-7] 141B, 143B and 144B (opcodes 60400B-60777B, 61400B-61777B, 62000B-62377B), which go to RAMTRAP, 16B, not to 5, 6 and 7 (AltoIICode3.mu U5-U7: RAMTRAP)" * doctest::skip(WITHOUT_PROMS)) {
  const PROMImageFiles      proms(AltoIIPROMs::dispatchFolder());
  const NewDispatchPROMChip newChip;
  const OldDispatchPROMChip oldChip;
  const DispatchPROM        newDispatch(&proms, &newChip);
  const DispatchPROM        oldDispatch(&proms, &oldChip);
  for (int address = 0; address < IDISP_PAGE + IR_1_TO_7_COUNT; address++) {
    if (address != 0141 && address != 0143 && address != 0144) {
      CHECK(oldDispatch.read(address) == newDispatch.read(address));
    }
  }
  CHECK(oldDispatch.read(0141) == RAMTRAP);
  CHECK(oldDispatch.read(0143) == RAMTRAP);
  CHECK(oldDispatch.read(0144) == RAMTRAP);
  CHECK(newDispatch.read(0141) == 5);
  CHECK(newDispatch.read(0143) == 6);
  CHECK(newDispatch.read(0144) == 7);
}

TEST_SUITE_END();
