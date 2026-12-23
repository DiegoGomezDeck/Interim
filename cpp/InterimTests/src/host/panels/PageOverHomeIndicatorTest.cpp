#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/PageOverHomeIndicator.hpp"


static const PageRect IPAD_WIDE(0, 0, 1194, 834);
static const PageRect IPAD_WIDE_SAFE(0, 0, 1194, 814);

TEST_CASE("PageOverHomeIndicator gives a room the whole height of a page wider than tall, down over the home indicator") {
  CHECK(PageOverHomeIndicator::of(IPAD_WIDE, IPAD_WIDE_SAFE, IPAD_WIDE_SAFE) == IPAD_WIDE);
  CHECK(PageOverHomeIndicator::of(IPAD_WIDE, IPAD_WIDE_SAFE, PageRect(300, 0, 894, 814)) == PageRect(300, 0, 894, 834));
}

TEST_CASE("PageOverHomeIndicator keeps the room out of the sides of an iPhone in landscape, where the Dynamic Island is") {
  CHECK(PageOverHomeIndicator::of(PageRect(0, 0, 852, 393), PageRect(59, 0, 734, 372), PageRect(59, 0, 734, 372)) == PageRect(59, 0, 734, 393));
}

TEST_CASE("PageOverHomeIndicator leaves the page above an open keyboard as it is") {
  const PageRect aboveTheKeyboard(0, 0, 1194, 534);
  CHECK(PageOverHomeIndicator::of(IPAD_WIDE, IPAD_WIDE_SAFE, aboveTheKeyboard) == aboveTheKeyboard);
}

TEST_CASE("PageOverHomeIndicator leaves a page taller than wide above the home indicator") {
  const PageRect safe(0, 59, 393, 759);
  CHECK(PageOverHomeIndicator::of(PageRect(0, 0, 393, 852), safe, safe) == safe);
}
