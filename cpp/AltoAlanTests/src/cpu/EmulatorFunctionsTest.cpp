#include "doctest.h"

#include "cpu/EmulatorFunctions.hpp"


TEST_CASE("EmulatorFunctions names the emulator's task-specific F2s with their codes of manual 3.4 and appendix A") {
  CHECK((int) EmulatorFunctions::BUSODD   == 010);
  CHECK((int) EmulatorFunctions::LOAD_DNS == 012);
  CHECK((int) EmulatorFunctions::ACDEST   == 013);
  CHECK((int) EmulatorFunctions::LOAD_IR  == 014);
  CHECK((int) EmulatorFunctions::IDISP    == 015);
  CHECK((int) EmulatorFunctions::ACSOURCE == 016);
}
