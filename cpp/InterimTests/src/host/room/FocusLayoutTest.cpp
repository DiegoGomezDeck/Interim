#include "doctest.h"

#include "host/panels/GeometryPrinting.hpp"
#include "room/FocusLayout.hpp"


static const PageSize ALTO(606, 808);
static const double   GAP        = 8;
static const double   NO_CAPTION = 0;
static const PageRect IPAD_11_PORTRAIT(0, 0, 834, 1194);
static const PageRect IPHONE_PORTRAIT(0, 0, 393, 852);
static const PageRect IPAD_11_LANDSCAPE(0, 0, 1194, 834);
static const PageRect WEB_WINDOW(0, 0, 1280, 720);

TEST_CASE("FocusLayout shows the only Alto of a room of one as big as the page allows, centred, as a host shows one Alto") {
  const FocusLayout one(IPAD_11_PORTRAIT, 1, 0, ALTO, GAP, NO_CAPTION);
  CHECK(one.frameOf(0) == PageRect(0, 41, 834, 1112));
}

TEST_CASE("FocusLayout shows the focused Alto as big as the page allows above a strip along the bottom of a portrait page, a fifth of its height") {
  CHECK(FocusLayout(IPAD_11_PORTRAIT, 3, 1, ALTO, GAP, NO_CAPTION).frameOf(1) == PageRect(61, 0, 711, 948));
  CHECK(FocusLayout(IPHONE_PORTRAIT, 4, 0, ALTO, GAP, NO_CAPTION).frameOf(0) == PageRect(0, 75, 393, 524));
}

TEST_CASE("FocusLayout shows the other Altos as thumbnails in a grid in the bottom strip of a portrait page, in the room's order") {
  const FocusLayout three(IPAD_11_PORTRAIT, 3, 1, ALTO, GAP, NO_CAPTION);
  CHECK(three.frameOf(0) == PageRect(235, 956, 178, 238));
  CHECK(three.frameOf(2) == PageRect(421, 956, 178, 238));
  const FocusLayout four(IPHONE_PORTRAIT, 4, 0, ALTO, GAP, NO_CAPTION);
  CHECK(four.frameOf(1) == PageRect(1, 684, 125, 166));
  CHECK(four.frameOf(2) == PageRect(134, 684, 125, 166));
  CHECK(four.frameOf(3) == PageRect(267, 684, 125, 166));
}

TEST_CASE("FocusLayout shows the focused Alto as big as the page allows left of a strip along the right of a landscape page, a fifth of its width") {
  CHECK(FocusLayout(IPAD_11_LANDSCAPE, 3, 0, ALTO, GAP, NO_CAPTION).frameOf(0) == PageRect(161, 0, 625, 834));
  CHECK(FocusLayout(WEB_WINDOW, 7, 3, ALTO, GAP, NO_CAPTION).frameOf(3) == PageRect(238, 0, 540, 720));
}

TEST_CASE("FocusLayout shows the other Altos as thumbnails in a grid in the right strip of a landscape page, in the room's order") {
  const FocusLayout three(IPAD_11_LANDSCAPE, 3, 0, ALTO, GAP, NO_CAPTION);
  CHECK(three.frameOf(1) == PageRect(956, 96, 238, 317));
  CHECK(three.frameOf(2) == PageRect(956, 421, 238, 317));
  const FocusLayout seven(WEB_WINDOW, 7, 3, ALTO, GAP, NO_CAPTION);
  CHECK(seven.frameOf(0) == PageRect(1024, 104, 124, 165));
  CHECK(seven.frameOf(2) == PageRect(1024, 277, 124, 165));
  CHECK(seven.frameOf(4) == PageRect(1156, 277, 124, 165));
  CHECK(seven.frameOf(6) == PageRect(1156, 450, 124, 165));
}

TEST_CASE("FocusLayout puts the strip along the bottom of a square page") {
  const FocusLayout two(PageRect(0, 0, 800, 800), 2, 0, ALTO, GAP, NO_CAPTION);
  CHECK(two.frameOf(0) == PageRect(163, 0, 474, 632));
  CHECK(two.frameOf(1) == PageRect(340, 640, 120, 160));
}

TEST_CASE("FocusLayout finds the Alto whose screen or thumbnail a tap or a click is on") {
  const FocusLayout three(IPAD_11_LANDSCAPE, 3, 0, ALTO, GAP, NO_CAPTION);
  CHECK(three.machineAt(PagePoint(400, 400)) == 0);
  CHECK(three.machineAt(PagePoint(1000, 200)) == 1);
  CHECK(three.machineAt(PagePoint(1000, 600)) == 2);
  CHECK(FocusLayout(IPAD_11_PORTRAIT, 1, 0, ALTO, GAP, NO_CAPTION).machineAt(PagePoint(100, 100)) == 0);
}

TEST_CASE("FocusLayout finds no Alto between the screen and the strip, between thumbnails or around them") {
  const FocusLayout three(IPAD_11_LANDSCAPE, 3, 0, ALTO, GAP, NO_CAPTION);
  CHECK_FALSE(three.machineAt(PagePoint(870, 400)).has_value());
  CHECK_FALSE(three.machineAt(PagePoint(1000, 417)).has_value());
  CHECK_FALSE(three.machineAt(PagePoint(1000, 50)).has_value());
  CHECK_FALSE(three.machineAt(PagePoint(80, 400)).has_value());
  CHECK_FALSE(FocusLayout(IPAD_11_PORTRAIT, 1, 0, ALTO, GAP, NO_CAPTION).machineAt(PagePoint(100, 20)).has_value());
}
