#include "doctest.h"

#include "cpu/NovaInstruction.hpp"


TEST_CASE("NovaInstruction DISP is IR[8-15] with BUS[0-7] zero when IR[6-7]=0, a page 0 address (manual 3.4)") {
  const unsigned short ir       = 0020377;
  const unsigned short pageZero = 0000377;
  CHECK(NovaInstruction::disp(ir) == pageZero);
}

TEST_CASE("NovaInstruction DISP sign-extends IR[8-15] when IR[6-7] is not 0, a relative address (manual 3.4)") {
  const int            rows                = 4;
  const unsigned short irs[rows]           = {0000600, 0001200, 0001777, 0000577};
  const unsigned short displacements[rows] = {0177600, 0177600, 0177777, 0000177};
  for (int row = 0; row < rows; row++) {
    CHECK(NovaInstruction::disp(irs[row]) == displacements[row]);
  }
}

TEST_CASE("NovaInstruction skips by the skip field IR[13-15] of an arithmetic instruction, from its result and carry: never, SKP, SZC, SNC, SZR, SNR, SEZ, SBN (manual 3.1)") {
  const int            skips                         = 8;
  const int            combinations                  = 4;
  const unsigned short irs[skips]                    = {0100000, 0100001, 0100002, 0100003, 0100004, 0100005, 0100006, 0100007};
  const unsigned short results[combinations]         = {0, 0, 0100, 0100};
  const bool           carries[combinations]         = {false, true, false, true};
  const bool           expected[skips][combinations] = {
    {false, false, false, false},
    {true,  true,  true,  true },
    {true,  false, true,  false},
    {false, true,  false, true },
    {true,  true,  false, false},
    {false, false, true,  true },
    {true,  true,  true,  false},
    {false, false, false, true }
  };
  for (int skip = 0; skip < skips; skip++) {
    for (int combination = 0; combination < combinations; combination++) {
      CHECK(NovaInstruction::skips(irs[skip], results[combination], carries[combination]) == expected[skip][combination]);
    }
  }
}

TEST_CASE("NovaInstruction carry of the carry field IR[10-11] of an arithmetic instruction: none keeps CARRY, Z clears it, O sets it, C complements it (manual 3.1)") {
  const int            cys                 = 4;
  const unsigned short irs[cys]            = {0100000, 0100020, 0100040, 0100060};
  const bool           fromClearCarry[cys] = {false, false, true, true};
  const bool           fromSetCarry[cys]   = {true, false, true, false};
  for (int cy = 0; cy < cys; cy++) {
    CHECK(NovaInstruction::carryOfCY(irs[cy], false) == fromClearCarry[cy]);
    CHECK(NovaInstruction::carryOfCY(irs[cy], true)  == fromSetCarry[cy]);
  }
}

TEST_CASE("NovaInstruction carry of the function field IR[5-7] of an arithmetic instruction: COM, MOV and AND keep the carry, NEG, INC, ADC, SUB and ADD complement it when ALUC0 is set (manual 3.1, ContrAlto 2)") {
  const int            functions            = 8;
  const unsigned short irs[functions]       = {0100000, 0100400, 0101000, 0101400, 0102000, 0102400, 0103000, 0103400};
  const bool           withALUC0[functions] = {false, true, false, true, true, true, true, false};
  for (int function = 0; function < functions; function++) {
    CHECK_FALSE(NovaInstruction::carryOfFunction(irs[function], false, false));
    CHECK(NovaInstruction::carryOfFunction(irs[function], true, false));
    CHECK(NovaInstruction::carryOfFunction(irs[function], false, true) == withALUC0[function]);
    CHECK(NovaInstruction::carryOfFunction(irs[function], true, true)  == !withALUC0[function]);
  }
}
