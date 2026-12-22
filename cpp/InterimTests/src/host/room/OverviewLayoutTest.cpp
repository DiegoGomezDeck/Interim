#include "doctest.h"

#include "host/panels/GeometryPrinting.hpp"
#include "room/OverviewLayout.hpp"


static const PageSize       ALTO(606, 808);
static const double         GAP        = 8;
static const double         NO_CAPTION = 0;
static const OverviewLayout THREE_ON_IPAD_11_LANDSCAPE(PageRect(0, 0, 1194, 834), 3, ALTO, GAP, NO_CAPTION);

TEST_CASE("OverviewLayout shows every Alto of the room, in a grid on the whole page, the first at the top left") {
  CHECK(THREE_ON_IPAD_11_LANDSCAPE.frameOf(0) == PageRect(1, 156, 392, 522));
  CHECK(THREE_ON_IPAD_11_LANDSCAPE.frameOf(1) == PageRect(401, 156, 392, 522));
  CHECK(THREE_ON_IPAD_11_LANDSCAPE.frameOf(2) == PageRect(801, 156, 392, 522));
}

TEST_CASE("OverviewLayout finds the Alto whose screen a tap or a click is on, none between them") {
  CHECK(THREE_ON_IPAD_11_LANDSCAPE.machineAt(PagePoint(500, 300)) == 1);
  CHECK(THREE_ON_IPAD_11_LANDSCAPE.machineAt(PagePoint(1000, 677)) == 2);
  CHECK_FALSE(THREE_ON_IPAD_11_LANDSCAPE.machineAt(PagePoint(397, 300)).has_value());
  CHECK_FALSE(THREE_ON_IPAD_11_LANDSCAPE.machineAt(PagePoint(500, 100)).has_value());
}
