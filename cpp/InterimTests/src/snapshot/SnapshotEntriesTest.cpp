#include "doctest.h"

#include "snapshot/SnapshotEntries.hpp"


static SnapshotEntries machineWith(unsigned short l, unsigned short sector) {
  SnapshotEntries processor = SnapshotEntries::section();
  SnapshotEntries disk      = SnapshotEntries::section();
  SnapshotEntries machine   = SnapshotEntries::section();
  processor.add("L", SnapshotEntries::number(l));
  disk.add("sector", SnapshotEntries::number(sector));
  machine.add("processor", processor);
  machine.add("disk", disk);
  return machine;
}

TEST_CASE("SnapshotEntries names the first entry that differs from another's by the sections it is in, and none when they are equal") {
  CHECK(machineWith(1, 2).firstDifferenceFrom(machineWith(1, 2)) == "");
  CHECK(machineWith(1, 2).firstDifferenceFrom(machineWith(1, 3)) == "disk/sector");
  CHECK(machineWith(1, 2).firstDifferenceFrom(machineWith(0, 3)) == "processor/L");
}

TEST_CASE("SnapshotEntries names the entry only one of the two has") {
  SnapshotEntries larger = machineWith(1, 2);
  larger.add("Orbit", SnapshotEntries::section());
  CHECK(larger.firstDifferenceFrom(machineWith(1, 2)) == "Orbit");
  CHECK(machineWith(1, 2).firstDifferenceFrom(larger) == "Orbit");
}
