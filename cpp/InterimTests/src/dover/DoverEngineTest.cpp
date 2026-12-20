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

TEST_CASE("DoverEngine takes ExternalCommand1 60001B then 60000B, a rising low-order bit, as a PrintRequest that turns PrintMode on, bit 1 of status word 0 (Orbit guide 2.4, 3.2; SprucePrinDover.bcpl FeedASheet)") {
  const unsigned short externalCommand1 = 060000;
  const unsigned short printRequest     = 060001;
  const unsigned short printMode        = 040000;
  DoverEngine          engine;
  TTLROSAdapter        adapter(&engine);
  adapter.command(externalCommand1);
  CHECK((adapter.statusWord(0) & printMode) == 0);
  adapter.command(printRequest);
  adapter.command(externalCommand1);
  CHECK((adapter.statusWord(0) & printMode) == printMode);
}

TEST_CASE("DoverEngine sends its first PageSync, CS-5(0), 375 scan-lines after the PrintRequest, about 250 ms at ContrAlto 2's 3500 scan-lines a second (Orbit guide 3.2 cold start; ContrAlto 2 DoverROS starts the engine at scan-line -375)") {
  const int   beforeCS5 = 375;
  DoverEngine engine;
  engine.externalCommand1(1);
  for (int scanLine = 1; scanLine < beforeCS5; scanLine++) {
    CHECK_FALSE(engine.scanLine());
  }
  CHECK(engine.scanLine());
}
