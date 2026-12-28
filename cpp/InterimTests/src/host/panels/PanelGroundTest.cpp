#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/PanelGround.hpp"


static const PageRect IPAD_WIDE(0, 0, 1194, 834);
static const PageRect IPAD_WIDE_SAFE(0, 0, 1194, 814);
static const PageRect IPHONE(0, 0, 393, 852);
static const PageRect IPHONE_SAFE(0, 59, 393, 759);
static const PageRect IPHONE_WIDE(0, 0, 852, 393);
static const PageRect IPHONE_WIDE_SAFE(59, 0, 734, 372);

TEST_CASE("PanelGround takes the keyboard down over the home indicator") {
  CHECK(PanelGround::of(IPAD_WIDE, IPAD_WIDE_SAFE, PageRect(0, 534, 1194, 280)) == PageRect(0, 534, 1194, 300));
}

TEST_CASE("PanelGround takes the keyboard to both sides of an iPhone in landscape") {
  CHECK(PanelGround::of(IPHONE_WIDE, IPHONE_WIDE_SAFE, PageRect(59, 92, 734, 280)) == PageRect(0, 92, 852, 301));
}

TEST_CASE("PanelGround takes a panel at a side to the top and the bottom of the page") {
  CHECK(PanelGround::of(IPHONE, IPHONE_SAFE, PageRect(0, 59, 176, 759)) == PageRect(0, 0, 176, 852));
}

TEST_CASE("PanelGround stops a panel at a side above an open keyboard") {
  CHECK(PanelGround::of(IPAD_WIDE, IPAD_WIDE_SAFE, PageRect(0, 0, 300, 534)) == PageRect(0, 0, 300, 534));
}

TEST_CASE("PanelGround reaches the bottom under a keyboard whose thickness is not a whole number") {
  const double   thickness = 0.6 * 393;
  const PageRect ground    = PanelGround::of(IPHONE, IPHONE_SAFE, PageRect(0, 818 - thickness, 393, thickness));
  CHECK(ground.maxY() == doctest::Approx(852));
}

TEST_CASE("PanelGround leaves a closed panel past the edge of the page as it is") {
  const PageRect closed(0, 834, 1194, 280);
  CHECK(PanelGround::of(IPAD_WIDE, IPAD_WIDE_SAFE, closed) == closed);
}
