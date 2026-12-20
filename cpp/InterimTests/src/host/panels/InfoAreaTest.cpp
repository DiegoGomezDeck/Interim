#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/InfoArea.hpp"


static const PageRect IPAD_11_PORTRAIT(0, 0, 834, 1194);
static const PageRect IPAD_11_LANDSCAPE(0, 0, 1194, 834);

TEST_CASE("InfoArea takes the room beside the screen, within a margin, the right one when both sides are as wide") {
  const std::optional<PageRect> info = InfoArea::in(IPAD_11_LANDSCAPE, PageRect(284, 0, 626, 834));
  REQUIRE(info.has_value());
  CHECK(*info == PageRect(926, 16, 252, 802));
}

TEST_CASE("InfoArea takes the side with more room") {
  const std::optional<PageRect> info = InfoArea::in(IPAD_11_LANDSCAPE, PageRect(500, 0, 626, 834));
  REQUIRE(info.has_value());
  CHECK(*info == PageRect(16, 16, 468, 802));
}

TEST_CASE("InfoArea takes the room below the screen, the one below when above and below are as tall") {
  const std::optional<PageRect> info = InfoArea::in(IPAD_11_PORTRAIT, PageRect(114, 193, 606, 808));
  REQUIRE(info.has_value());
  CHECK(*info == PageRect(16, 1017, 802, 161));
}

TEST_CASE("InfoArea takes the room above the screen when it is taller") {
  const std::optional<PageRect> info = InfoArea::in(IPAD_11_PORTRAIT, PageRect(114, 300, 606, 808));
  REQUIRE(info.has_value());
  CHECK(*info == PageRect(16, 16, 802, 268));
}

TEST_CASE("InfoArea takes the room of the page the panels leave free") {
  const std::optional<PageRect> info = InfoArea::in(PageRect(0, 0, 634, 1194), PageRect(14, 193, 606, 808));
  REQUIRE(info.has_value());
  CHECK(*info == PageRect(16, 1017, 602, 161));
}

TEST_CASE("InfoArea takes no room narrower than 240 points or shorter than 120") {
  CHECK_FALSE(InfoArea::in(IPAD_11_PORTRAIT, PageRect(0, 41, 834, 1112)).has_value());
  CHECK_FALSE(InfoArea::in(PageRect(0, 0, 994, 834), PageRect(184, 0, 626, 834)).has_value());
  CHECK(InfoArea::in(PageRect(0, 0, 1092, 834), PageRect(0, 0, 852, 834)).has_value());
  CHECK(InfoArea::in(PageRect(0, 0, 834, 928), PageRect(0, 0, 834, 808)).has_value());
  CHECK_FALSE(InfoArea::in(PageRect(0, 0, 1091, 834), PageRect(0, 0, 852, 834)).has_value());
  CHECK_FALSE(InfoArea::in(PageRect(0, 0, 834, 927), PageRect(0, 0, 834, 808)).has_value());
}

TEST_CASE("InfoArea takes no room around a pixel perfect screen that nearly fills the page the keyboard leaves free") {
  CHECK_FALSE(InfoArea::in(PageRect(0, 0, 834, 914), PageRect(114, 53, 606, 808)).has_value());
}
