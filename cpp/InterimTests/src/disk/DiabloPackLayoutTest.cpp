#include "doctest.h"

#include "disk/DiabloPackLayout.hpp"
#include "disk/DiskRecord.hpp"


static const int SECTOR_BYTES   = 534;
static const int CYLINDER_BYTES = 2 * 12 * SECTOR_BYTES;

TEST_CASE("DiabloPackLayout places each word of a pack image as ContrAlto 2 loads it: per cylinder, head and sector, 534 bytes of one skipped word, 2 header, 8 label and 256 data words") {
  const int sector = ((1 * 2 + 1) * 12 + 2) * SECTOR_BYTES;
  CHECK(DiabloPackLayout::offsetOf(0, 0, 0, DiskRecord::HEADER, 0) == 2);
  CHECK(DiabloPackLayout::offsetOf(1, 1, 2, DiskRecord::HEADER, 1) == sector + 2 + 2);
  CHECK(DiabloPackLayout::offsetOf(1, 1, 2, DiskRecord::LABEL, 3)  == sector + 2 + 4 + 6);
  CHECK(DiabloPackLayout::offsetOf(1, 1, 2, DiskRecord::DATA, 255) == sector + 2 + 20 + 510);
}

TEST_CASE("DiabloPackLayout takes only images of one or more whole cylinders") {
  CHECK(DiabloPackLayout::isWholeCylinders(CYLINDER_BYTES));
  CHECK(DiabloPackLayout::isWholeCylinders(203 * CYLINDER_BYTES));
  CHECK_FALSE(DiabloPackLayout::isWholeCylinders(0));
  CHECK_FALSE(DiabloPackLayout::isWholeCylinders(CYLINDER_BYTES + 1));
}

TEST_CASE("DiabloPackLayout tells the geometry of a pack from the bytes of its image: 203 cylinders of a Diablo 31, 406 of a Diablo 44") {
  CHECK(DiabloPackLayout::geometryOf(203 * CYLINDER_BYTES).cylinders() == 203);
  CHECK(DiabloPackLayout::geometryOf(406 * CYLINDER_BYTES).cylinders() == 406);
  CHECK(DiabloPackLayout::geometryOf(CYLINDER_BYTES).heads()           == 2);
  CHECK(DiabloPackLayout::geometryOf(CYLINDER_BYTES).sectors()         == 12);
}
