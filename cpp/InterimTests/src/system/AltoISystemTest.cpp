#include "doctest.h"

#include "input/InputDevices.hpp"
#include "system/AltoISystem.hpp"


TEST_CASE("AltoISystem makes the input devices of the Alto I, whose UTILIN reads all ones while idle: bit 6 is SPARE1, pulled up by 330 ohms (AltoI_Schematics MEM INT p.7), as in ContrAlto 2") {
  const int           utilin = 0177030;
  const AltoISystem   altoI;
  InputDevices* const devices = altoI.newInputDevices();
  CHECK(devices->read(utilin) == 0177777);
  delete devices;
}
