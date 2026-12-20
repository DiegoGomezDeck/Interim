#include "doctest.h"

#include "acceptance/InterimResources.hpp"
#include "files/PROMImageFiles.hpp"
#include "input/MousePROM.hpp"

#include <filesystem>


TEST_SUITE_BEGIN("acceptance");

static const std::string ALTO_II_PROMS = InterimResources::folder() + "/restricted/roms/alto-ii/AltoPROMs_20070612";
static const bool        WITHOUT_DUMP  = !std::filesystem::is_regular_file(ALTO_II_PROMS + "/MADR.A32");
static const int         ADDRESSES     = 0400;
static const int         DATA_BITS     = 4;

static int busBits12To15(unsigned int nbus) {
  int bits = 0;
  for (int bit = 0; bit < DATA_BITS; bit++) {
    const int d = ((nbus >> bit) & 1) ^ 1;
    bits        = bits | (d << (DATA_BITS - 1 - bit));
  }
  return bits;
}

TEST_CASE("MousePROM reads at every one of its 256 addresses what the Alto II MADR.A32 dump (alto_firmware AltoPROMs_20070612, the same bytes as Alto_II_XM_Firmware) puts on BUS[12-15]: its outputs D0-D3, inverted by the 7438 gated by READM, drive BUS[12] to BUS[15] (217173G AIM sheets 9 and 10; SALTO alto.c madr.a32: dxor 017, D0-D3 reversed)" * doctest::skip(WITHOUT_DUMP)) {
  const PROMImageFiles proms(ALTO_II_PROMS);
  REQUIRE(proms.size("MADR.A32") == ADDRESSES);
  for (int address = 0; address < ADDRESSES; address++) {
    CHECK(MousePROM::read(address) == busBits12To15(proms.read("MADR.A32", address)));
  }
}

TEST_SUITE_END();
