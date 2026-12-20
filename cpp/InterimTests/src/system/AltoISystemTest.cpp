#include "doctest.h"

#include "input/InputDevices.hpp"
#include "system/AltoISystem.hpp"


TEST_CASE("AltoISystem makes the input devices of the Alto I, whose UTILIN reads all ones while idle: bit 6 is SPARE1, pulled up by 330 ohms (AltoI_Schematics MEM INT p.7), as in ContrAlto 2") {
  const int           utilin  = 0177030;
  const AltoISystem   altoI;
  InputDevices* const devices = altoI.newInputDevices();
  CHECK(devices->read(utilin) == 0177777);
  delete devices;
}

TEST_CASE("AltoISystem makes the input devices of the Alto I, which has no XBUS: 177020B-177023B read 0, as the 330 ohm pull-ups on -MD give when no mux drives it (AltoI_Schematics MEM INT p.3, p.7), as in ContrAlto 2") {
  const int           xbus    = 0177020;
  const AltoISystem   altoI;
  InputDevices* const devices = altoI.newInputDevices();
  for (int address = xbus; address < xbus + 4; address++) {
    CHECK(devices->read(address) == 0);
  }
  delete devices;
}

TEST_CASE("AltoISystem names as its dispatch PROM ACSOURCE.NEW, the Alto I DP14 (alto_firmware DP14.BIN), read with its data lines inverted and in reverse order, as ContrAlto 2 loads it") {
  const AltoISystem altoI;
  CHECK(altoI.dispatchPROMChip().prom() == "ACSOURCE.NEW");
  CHECK(altoI.dispatchPROMChip().dispatchOf(1u) == 7u);
}
