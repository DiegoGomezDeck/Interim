#include "doctest.h"

#include "host/room/ArrangementPages.hpp"
#include "room/AloneArrangement.hpp"


TEST_CASE("AloneArrangement shows one Alto only, as large as the whole page allows, its title turned in the black margin on its left") {
  const ScreenPlacement placement = AloneArrangement(IPAD_LANDSCAPE, 1).placement();
  CHECK(placement.shows(1));
  CHECK_FALSE(placement.shows(0));
  CHECK(isAt(placement.frameOf(1), 313.00, 13.00, 606, 808));
  CHECK(placement.hasTurnedTitle(1));
}

TEST_CASE("AloneArrangement puts the title in the margin above on a tall page, and takes no zoom for it") {
  const ScreenPlacement placement = AloneArrangement(IPAD_PORTRAIT, 0).placement();
  CHECK(isAt(placement.frameOf(0), 0.00, 60.00, 834, 1112));
  CHECK_FALSE(placement.hasTurnedTitle(0));
}

TEST_CASE("AloneArrangement keeps space for the title on a page of the shape of the Alto's screen, which leaves no margin") {
  const ScreenPlacement placement = AloneArrangement(AltoPage(PageRect(0, 0, 909, 1212), ALTO, 1), 0).placement();
  const PageRect        title     = placement.titleOf(0);
  CHECK(title.minX() >= 0);
  CHECK(title.minY() >= 0);
}
