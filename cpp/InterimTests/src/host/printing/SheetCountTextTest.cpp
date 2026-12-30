#include "doctest.h"

#include "printing/SheetCountText.hpp"


TEST_CASE("SheetCountText says how many sheets an Alto printed") {
  CHECK(SheetCountText::of(0) == "No sheets yet");
  CHECK(SheetCountText::of(1) == "1 sheet");
  CHECK(SheetCountText::of(2) == "2 sheets");
}
