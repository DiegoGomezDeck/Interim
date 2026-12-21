#include "doctest.h"

#include "host/panels/GeometryPrinting.hpp"
#include "room/FocusLayout.hpp"


static const PageSize ALTO(606, 808);
static const double   GAP = 8;
static const PageRect IPAD_11_PORTRAIT(0, 0, 834, 1194);
static const PageRect IPHONE_PORTRAIT(0, 0, 393, 852);

TEST_CASE("FocusLayout shows the only Alto of a room of one as big as the page allows, centred, as a host shows one Alto") {
  const FocusLayout one(IPAD_11_PORTRAIT, 1, 0, ALTO, GAP);
  CHECK(one.frameOf(0) == PageRect(0, 41, 834, 1112));
}

TEST_CASE("FocusLayout shows the focused Alto as big as the page allows above a strip along the bottom of a portrait page, a fifth of its height") {
  CHECK(FocusLayout(IPAD_11_PORTRAIT, 3, 1, ALTO, GAP).frameOf(1) == PageRect(61, 0, 711, 948));
  CHECK(FocusLayout(IPHONE_PORTRAIT, 4, 0, ALTO, GAP).frameOf(0) == PageRect(0, 75, 393, 524));
}

TEST_CASE("FocusLayout shows the other Altos as thumbnails in a grid in the bottom strip of a portrait page, in the room's order") {
  const FocusLayout three(IPAD_11_PORTRAIT, 3, 1, ALTO, GAP);
  CHECK(three.frameOf(0) == PageRect(235, 956, 178, 238));
  CHECK(three.frameOf(2) == PageRect(421, 956, 178, 238));
  const FocusLayout four(IPHONE_PORTRAIT, 4, 0, ALTO, GAP);
  CHECK(four.frameOf(1) == PageRect(1, 684, 125, 166));
  CHECK(four.frameOf(2) == PageRect(134, 684, 125, 166));
  CHECK(four.frameOf(3) == PageRect(267, 684, 125, 166));
}
