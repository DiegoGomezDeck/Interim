#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/DrivesLayout.hpp"


static const DrivesLayout DRIVES(377, 50);

TEST_CASE("DrivesLayout puts the pack of each drive beside its label, in line with the values of the Alto's description above") {
  CHECK(DRIVES.labelFrame(0) == PageRect(14, 0, 68, 20));
  CHECK(DRIVES.packFrame(0) == PageRect(82, 0, 281, 20));
  CHECK(DRIVES.labelFrame(1) == PageRect(14, 82, 68, 20));
}

TEST_CASE("DrivesLayout puts the buttons of a drive in a row under its pack, each as wide as it asks and 44 points high for a finger") {
  const PageRect change = DRIVES.firstButtonFrame(1, 90);
  CHECK(change == PageRect(14, 108, 90, 44));
  CHECK(DRIVES.buttonFrameAfter(change, 100) == PageRect(112, 108, 100, 44));
}

TEST_CASE("DrivesLayout ends with the note under both drives, as wide as the card leaves") {
  CHECK(DrivesLayout::textWidthIn(377) == 349);
  CHECK(DRIVES.noteFrame() == PageRect(14, 164, 349, 50));
  CHECK(DRIVES.height() == 228);
}
