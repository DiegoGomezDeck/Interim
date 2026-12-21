#include "doctest.h"

#include "host/panels/GeometryPrinting.hpp"
#include "room/ScreenGrid.hpp"


static const PageSize ALTO(606, 808);
static const double   GAP = 8;
static const PageRect IPAD_11_PORTRAIT(0, 0, 834, 1194);
static const PageRect IPAD_11_LANDSCAPE(0, 0, 1194, 834);

TEST_CASE("ScreenGrid makes one screen as big as its area allows with the Alto's proportions, in whole points, centred") {
  CHECK(ScreenGrid(IPAD_11_PORTRAIT, 1, ALTO, GAP).frameOf(0) == PageRect(0, 41, 834, 1112));
  CHECK(ScreenGrid(IPAD_11_LANDSCAPE, 1, ALTO, GAP).frameOf(0) == PageRect(284, 0, 625, 834));
}
