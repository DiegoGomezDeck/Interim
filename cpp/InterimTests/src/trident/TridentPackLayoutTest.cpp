#include "doctest.h"

#include "disk/DiskRecord.hpp"
#include "disk/PackGeometry.hpp"
#include "trident/TridentPackLayout.hpp"


TEST_CASE("TridentPackLayout sizes an image as ContrAlto 2 does: 2074 bytes a sector, 76063950 for a T-80 and 289043010 for a T-300") {
  const int sectorBytes = TridentPackLayout::SECTOR_BYTES;
  CHECK(sectorBytes                                       == 2074);
  CHECK(TridentPackLayout::imageBytes(PackGeometry::T80)  == 76063950);
  CHECK(TridentPackLayout::imageBytes(PackGeometry::T300) == 289043010);
}

TEST_CASE("TridentPackLayout places each word in the bytes of its sector: one skipped word, 2 header, 10 label and 1024 data words") {
  CHECK(TridentPackLayout::offsetInSectorOf(DiskRecord::HEADER, 0)  == 2);
  CHECK(TridentPackLayout::offsetInSectorOf(DiskRecord::HEADER, 1)  == 4);
  CHECK(TridentPackLayout::offsetInSectorOf(DiskRecord::LABEL, 0)   == 6);
  CHECK(TridentPackLayout::offsetInSectorOf(DiskRecord::DATA, 0)    == 26);
  CHECK(TridentPackLayout::offsetInSectorOf(DiskRecord::DATA, 1023) == 2072);
}
