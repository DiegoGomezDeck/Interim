#include "doctest.h"

#include "BlankTridentPack.hpp"


TEST_CASE("BlankTridentPack names the blank packs a run puts in a Trident drive, of a T-80 or a T-300, as ContrAlto 2's New Trident makes them, and no path to an image") {
  CHECK(BlankTridentPack::isNamed("blank T-80"));
  CHECK(BlankTridentPack::isNamed("blank T-300"));
  CHECK_FALSE(BlankTridentPack::isNamed("disks/trident/spruce-server.dsk300"));
  CHECK_FALSE(BlankTridentPack::isNamed(""));
}
