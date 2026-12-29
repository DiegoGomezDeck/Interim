#include "doctest.h"

#include "host/panels/GeometryPrinting.hpp"
#include "room/ScreenPlacement.hpp"
#include "room/TitleBars.hpp"


static const PageRect LEFT(30, 40, 100, 200);
static const PageRect RIGHT(180, 40, 100, 200);

TEST_CASE("ScreenPlacement puts the title above the screen, touching it, aligned with its left, as long as the short side of the screen") {
  const ScreenPlacement placement({ { 0, TitledScreen(LEFT, TitleBars::shown().above()) } }, 1);
  CHECK(placement.titleOf(0) == PageRect(30, 2, 100, 38));
  CHECK_FALSE(placement.hasTurnedTitle(0));
}

TEST_CASE("ScreenPlacement puts a turned title on the left of the screen, touching it, aligned with its top, as long as the short side of the screen") {
  const ScreenPlacement placement({ { 0, TitledScreen(LEFT, TitleBars::shown().turned()) } }, 1);
  CHECK(placement.titleOf(0) == PageRect(-8, 40, 38, 100));
  CHECK(placement.hasTurnedTitle(0));
}

TEST_CASE("ScreenPlacement finds the Alto whose screen a point is on, none in a gap nor on a title") {
  const ScreenPlacement placement({ { 0, TitledScreen(LEFT, TitleBars::shown().above()) }, { 1, TitledScreen(RIGHT, TitleBars::shown().above()) } }, 1);
  CHECK(placement.machineAt(PagePoint(31, 41)) == 0);
  CHECK(placement.machineAt(PagePoint(200, 200)) == 1);
  CHECK_FALSE(placement.machineAt(PagePoint(150, 100)).has_value());
  CHECK_FALSE(placement.machineAt(PagePoint(31, 30)).has_value());
}

TEST_CASE("ScreenPlacement reaches a place that a screen or its title takes part of") {
  const ScreenPlacement placement({ { 0, TitledScreen(PageRect(100, 100, 200, 300), TitleBars::shown().above()) } }, 1);
  CHECK(placement.reaches(PageRect(290, 390, 44, 44)));
  CHECK(placement.reaches(PageRect(100, 60, 44, 10)));
  CHECK_FALSE(placement.reaches(PageRect(300, 400, 44, 44)));
}
