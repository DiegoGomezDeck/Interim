#include "doctest.h"

#include "cpu/Registers.hpp"
#include "snapshot/SnapshotCopy.hpp"


static const int R_COUNT = 32;

TEST_CASE("Registers start with 0 in every R, in T and in L, as ContrAlto resets them") {
  const unsigned short zero      = 0;
  const Registers      registers = Registers();
  for (int rsel = 0; rsel < R_COUNT; rsel++) {
    CHECK(registers.r(rsel) == zero);
  }
  CHECK(registers.t() == zero);
  CHECK(registers.l() == zero);
}

TEST_CASE("Registers loadR changes only the R that RSEL selects") {
  const int            r5   = 5;
  const unsigned short word = 0x1234;
  const unsigned short zero = 0;
  Registers            registers;
  registers.loadR(r5, word);
  for (int rsel = 0; rsel < R_COUNT; rsel++) {
    CHECK(registers.r(rsel) == (rsel == r5 ? word : zero));
  }
  CHECK(registers.t() == zero);
  CHECK(registers.l() == zero);
}

TEST_CASE("Registers loadT changes only T") {
  const unsigned short word = 0x1234;
  const unsigned short zero = 0;
  Registers            registers;
  registers.loadT(word);
  CHECK(registers.t() == word);
  CHECK(registers.l() == zero);
}

TEST_CASE("Registers loadL changes only L") {
  const unsigned short word = 0x1234;
  const unsigned short zero = 0;
  Registers            registers;
  registers.loadL(word);
  CHECK(registers.l() == word);
  CHECK(registers.t() == zero);
}

TEST_CASE("Registers start with 0 in M and with ALUC0, SKIP and CARRY clear") {
  const unsigned short zero      = 0;
  const Registers      registers = Registers();
  CHECK(registers.m() == zero);
  CHECK_FALSE(registers.aluc0());
  CHECK_FALSE(registers.skip());
  CHECK_FALSE(registers.carry());
}

TEST_CASE("Registers keep the emulator's CARRY flip flop, distinct from ALUC0 (manual 3.4)") {
  Registers registers;
  registers.loadCARRY(true);
  CHECK(registers.carry());
  CHECK_FALSE(registers.aluc0());
  registers.loadCARRY(false);
  CHECK_FALSE(registers.carry());
}

TEST_CASE("Registers keep the S registers of the Alto II RAM board, 8 banks of 32 that start at 0, each loaded apart (manual 8.4)") {
  const int            banks = 8;
  const int            rsels = 32;
  const unsigned short zero  = 0;
  const unsigned short word  = 0123456;
  const int            bank  = 5;
  const int            rsel  = 017;
  Registers            registers;
  for (int b = 0; b < banks; b++) {
    for (int r = 0; r < rsels; r++) {
      CHECK(registers.s(b, r) == zero);
    }
  }
  registers.loadS(bank, rsel, word);
  CHECK(registers.s(bank, rsel) == word);
  CHECK(registers.s(0, rsel) == zero);
  CHECK(registers.s(bank, 0) == zero);
  CHECK(registers.r(rsel) == zero);
}

TEST_CASE("Registers restored from a snapshot hold the R, S, T, L, M and IR registers and the ALUC0, SKIP and CARRY flip flops they were saved with") {
  Registers saved;
  saved.loadR(0, 01);
  saved.loadR(31, 0177777);
  saved.loadS(0, 1, 02);
  saved.loadS(7, 31, 03);
  saved.loadT(04);
  saved.loadL(05);
  saved.loadM(06);
  saved.loadIR(07);
  saved.loadALUC0(true);
  saved.loadSKIP(true);
  saved.loadCARRY(true);
  Registers restored;
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.r(0) == 01);
  CHECK(restored.r(31) == 0177777);
  CHECK(restored.s(0, 1) == 02);
  CHECK(restored.s(7, 31) == 03);
  CHECK(restored.t() == 04);
  CHECK(restored.l() == 05);
  CHECK(restored.m() == 06);
  CHECK(restored.ir() == 07);
  CHECK(restored.aluc0());
  CHECK(restored.skip());
  CHECK(restored.carry());
}
