#include "doctest.h"

#include "disk/DiskRecord.hpp"
#include "trident/TridentGeometry.hpp"


TEST_CASE("TridentGeometry gives the T-80 815 cylinders, 5 heads and 9 sectors a track, and the T-300 19 heads, as TFS's tables do") {
  CHECK(TridentGeometry::T80.cylinders()  == 815);
  CHECK(TridentGeometry::T80.heads()      == 5);
  CHECK(TridentGeometry::T80.sectors()    == 9);
  CHECK(TridentGeometry::T300.cylinders() == 815);
  CHECK(TridentGeometry::T300.heads()     == 19);
  CHECK(TridentGeometry::T300.sectors()   == 9);
}

TEST_CASE("TridentGeometry gives every Trident sector a header of 2 words, a label of 10 and data of 1024, as the Trident memo does") {
  CHECK(TridentGeometry::wordsOf(DiskRecord::HEADER) == 2);
  CHECK(TridentGeometry::wordsOf(DiskRecord::LABEL)  == 10);
  CHECK(TridentGeometry::wordsOf(DiskRecord::DATA)   == 1024);
}

TEST_CASE("TridentGeometry numbers the sectors of a pack track by track, the heads of a cylinder before the next cylinder") {
  CHECK(TridentGeometry::T80.sectorIndex(0, 0, 0)  == 0);
  CHECK(TridentGeometry::T80.sectorIndex(0, 0, 8)  == 8);
  CHECK(TridentGeometry::T80.sectorIndex(0, 1, 0)  == 9);
  CHECK(TridentGeometry::T80.sectorIndex(1, 0, 0)  == 45);
  CHECK(TridentGeometry::T300.sectorIndex(1, 2, 3) == 192);
  CHECK(TridentGeometry::T80.sectorCount()         == 36675);
  CHECK(TridentGeometry::T300.sectorCount()        == 139365);
}
