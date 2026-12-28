#include "doctest.h"

#include "panels/StartText.hpp"


TEST_CASE("StartText offers to start from scratch, says what that is, and titles the snapshots") {
  CHECK(StartText::fromScratch() == "Start from scratch");
  CHECK(StartText::aboutScratch() == "Every Alto starts from its disks, and you type the commands of the help.");
  CHECK(StartText::snapshots() == "Or start from a snapshot");
}
