#include "doctest.h"

#include "cpu/MicrocodeNames.hpp"
#include "cpu/Task.hpp"


TEST_CASE("MicrocodeNames names the standard tasks as manual appendix D does, and the unused task numbers as unused") {
  CHECK(MicrocodeNames::task(Task::EMULATOR)  == "emulator");
  CHECK(MicrocodeNames::task(Task::KSEC)      == "KSEC");
  CHECK(MicrocodeNames::task(Task::ETHER)     == "ETHER");
  CHECK(MicrocodeNames::task(Task::MRT)       == "MRT");
  CHECK(MicrocodeNames::task(Task::DWT)       == "DWT");
  CHECK(MicrocodeNames::task(Task::CURT)      == "CURT");
  CHECK(MicrocodeNames::task(Task::DHT)       == "DHT");
  CHECK(MicrocodeNames::task(Task::DVT)       == "DVT");
  CHECK(MicrocodeNames::task(Task::PART)      == "PART");
  CHECK(MicrocodeNames::task(Task::KWD)       == "KWD");
  CHECK(MicrocodeNames::task(Task::UNUSED_1)  == "unused");
  CHECK(MicrocodeNames::task(Task::UNUSED_17) == "unused");
}
