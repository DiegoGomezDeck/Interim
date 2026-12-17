#include "doctest.h"

#include "cpu/EmulatorFunctions.hpp"


TEST_CASE("EmulatorFunctions names the emulator's task-specific F2s with their codes of manual 3.4 and appendix A") {
  CHECK((int) EmulatorFunctions::BUSODD   == 010);
  CHECK((int) EmulatorFunctions::MAGIC    == 011);
  CHECK((int) EmulatorFunctions::LOAD_DNS == 012);
  CHECK((int) EmulatorFunctions::ACDEST   == 013);
  CHECK((int) EmulatorFunctions::LOAD_IR  == 014);
  CHECK((int) EmulatorFunctions::IDISP    == 015);
  CHECK((int) EmulatorFunctions::ACSOURCE == 016);
}

TEST_CASE("EmulatorFunctions names the emulator's task-specific bus sources, the S registers of the RAM board, with their codes of manual 8.4 and appendix A") {
  CHECK((int) EmulatorFunctions::READ_SLOCATION == 3);
  CHECK((int) EmulatorFunctions::LOAD_SLOCATION == 4);
}

TEST_CASE("EmulatorFunctions names the emulator's F1s of the SIO instruction with their codes of manual 3.4 and appendix A") {
  CHECK((int) EmulatorFunctions::RSNF   == 016);
  CHECK((int) EmulatorFunctions::STARTF == 017);
}
