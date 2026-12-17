#include "doctest.h"

#include "cpu/Registers.hpp"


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
