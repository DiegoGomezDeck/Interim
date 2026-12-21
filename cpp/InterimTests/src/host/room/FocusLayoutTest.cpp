#include "doctest.h"

#include "host/panels/GeometryPrinting.hpp"
#include "room/FocusLayout.hpp"


static const PageSize ALTO(606, 808);
static const double   GAP = 8;
static const PageRect IPAD_11_PORTRAIT(0, 0, 834, 1194);

TEST_CASE("FocusLayout shows the only Alto of a room of one as big as the page allows, centred, as a host shows one Alto") {
  const FocusLayout one(IPAD_11_PORTRAIT, 1, 0, ALTO, GAP);
  CHECK(one.frameOf(0) == PageRect(0, 41, 834, 1112));
}
