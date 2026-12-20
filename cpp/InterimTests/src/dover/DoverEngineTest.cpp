#include "doctest.h"

#include "dover/DoverEngine.hpp"
#include "dover/TTLROSAdapter.hpp"


TEST_CASE("DoverEngine reports the engine ready as Spruce's ROSCheck wants it, (word 9 & 2100B) = 2000B and (word 8 & 2004B) = 4, with ID 0 and serial 0, a Dover I (SprucePrinDover.bcpl ROSCheck; Orbit guide 2.4, 3.3; ContrAlto 2 DoverROS w8 0x0094, w9 0x0404)") {
  DoverEngine   engine;
  TTLROSAdapter adapter(&engine);
  CHECK((adapter.statusWord(9) & 02100) == 02000);
  CHECK((adapter.statusWord(8) & 02004) == 04);
  CHECK(adapter.statusWord(10) == 0);
  CHECK(adapter.statusWord(11) == 0);
}
