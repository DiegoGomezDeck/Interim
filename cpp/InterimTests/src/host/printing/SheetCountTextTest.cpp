#include "doctest.h"

#include "printing/SheetCountText.hpp"


TEST_CASE("SheetCountText says how many sheets an Alto printed") {
  CHECK(SheetCountText::of(0) == "No sheets yet");
  CHECK(SheetCountText::of(1) == "1 sheet");
  CHECK(SheetCountText::of(2) == "2 sheets");
}

TEST_CASE("SheetCountText offers to see the sheets") {
  CHECK(SheetCountText::seeThem(1) == "See the sheet");
  CHECK(SheetCountText::seeThem(17) == "See the 17 sheets");
}
