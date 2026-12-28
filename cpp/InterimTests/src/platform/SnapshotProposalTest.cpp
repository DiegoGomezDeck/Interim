#include "doctest.h"

#include "snapshots/SnapshotProposal.hpp"

#include <ctime>


static std::time_t morning() {
  std::tm date = {};
  date.tm_year  = 2026 - 1900;
  date.tm_mon   = 11;
  date.tm_mday  = 3;
  date.tm_hour  = 9;
  date.tm_min   = 5;
  date.tm_isdst = -1;
  return std::mktime(&date);
}

TEST_CASE("SnapshotProposal names a snapshot after its demo, with no folder nor extension, and the local day and time") {
  CHECK(SnapshotProposal::of("rooms/network-mail.json", morning()) == "network-mail-2026-12-03 09.05");
  CHECK(SnapshotProposal::of("xmsmall.json", morning()) == "xmsmall-2026-12-03 09.05");
}
