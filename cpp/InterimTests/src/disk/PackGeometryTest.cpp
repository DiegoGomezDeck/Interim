#include "doctest.h"

#include "disk/PackGeometry.hpp"


TEST_CASE("PackGeometry gives the T-80 815 cylinders, 5 heads and 9 sectors a track, and the T-300 19 heads, as TFS's tables do") {
  CHECK(PackGeometry::T80.cylinders()  == 815);
  CHECK(PackGeometry::T80.heads()      == 5);
  CHECK(PackGeometry::T80.sectors()    == 9);
  CHECK(PackGeometry::T300.cylinders() == 815);
  CHECK(PackGeometry::T300.heads()     == 19);
  CHECK(PackGeometry::T300.sectors()   == 9);
}

TEST_CASE("PackGeometry numbers the sectors of a pack track by track, the heads of a cylinder before the next cylinder") {
  CHECK(PackGeometry::T80.sectorIndex(0, 0, 0)  == 0);
  CHECK(PackGeometry::T80.sectorIndex(0, 0, 8)  == 8);
  CHECK(PackGeometry::T80.sectorIndex(0, 1, 0)  == 9);
  CHECK(PackGeometry::T80.sectorIndex(1, 0, 0)  == 45);
  CHECK(PackGeometry::T300.sectorIndex(1, 2, 3) == 192);
  CHECK(PackGeometry::T80.sectorCount()         == 36675);
  CHECK(PackGeometry::T300.sectorCount()        == 139365);
}
