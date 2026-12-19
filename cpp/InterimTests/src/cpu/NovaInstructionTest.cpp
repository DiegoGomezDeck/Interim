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
