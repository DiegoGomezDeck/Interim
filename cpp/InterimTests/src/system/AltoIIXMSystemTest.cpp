#include "doctest.h"

#include "system/AltoIIXMSystem.hpp"


TEST_CASE("AltoIIXMSystem names as its dispatch PROM ACSOURCE.OLD, the 2KCTL.U3 of the Alto II 2K control board (alto_firmware AltoPROMs_20070612; CM-54), read with its data lines inverted and in order, as SALTO loads 2kctl.u3, where ContrAlto 2 loads ACSOURCE.NEW") {
  const AltoIIXMSystem altoII;
  CHECK(altoII.dispatchPROMChip().prom() == "ACSOURCE.OLD");
  CHECK(altoII.dispatchPROMChip().dispatchOf(1u) == 016u);
}
