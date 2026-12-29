#include "doctest.h"

#include "disk/PackGeometry.hpp"
#include "session/TridentPackGeometry.hpp"

#include <stdexcept>


TEST_CASE("TridentPackGeometry gives the geometry of a Trident pack from what the run names: a blank pack, or an image by its extension") {
  CHECK(TridentPackGeometry::of("blank T-80").heads()       == PackGeometry::T80.heads());
  CHECK(TridentPackGeometry::of("blank T-300").heads()      == PackGeometry::T300.heads());
  CHECK(TridentPackGeometry::of("disks/ifs.dsk80").heads()  == PackGeometry::T80.heads());
  CHECK(TridentPackGeometry::of("disks/ifs.dsk300").heads() == PackGeometry::T300.heads());
}

TEST_CASE("TridentPackGeometry refuses an image that is neither .dsk80 nor .dsk300") {
  CHECK_THROWS_WITH_AS(TridentPackGeometry::of("ifs.dsk"), "neither a .dsk80 nor a .dsk300 Trident pack image ifs.dsk", std::invalid_argument);
}
