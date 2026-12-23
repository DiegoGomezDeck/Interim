#include "panels/PowerOnButtonLayout.hpp"

#include "GeometryPrinting.hpp"
#include "doctest.h"


TEST_CASE("PowerOnButtonLayout puts the button that powers an Alto on in the middle of its screen") {
  CHECK(PowerOnButtonLayout::frameIn(PageRect(10, 20, 606, 808)) == PageRect(253, 402, 120, 44));
}

TEST_CASE("PowerOnButtonLayout keeps the button within the screen of a small Alto") {
  CHECK(PowerOnButtonLayout::frameIn(PageRect(0, 0, 90, 120)) == PageRect(0, 38, 90, 44));
}
