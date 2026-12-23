#include "panels/AltoTitleLayout.hpp"

#include "doctest.h"


static const double NAME      = 100;
static const double THICKNESS = 20;

TEST_CASE("AltoTitleLayout is as long as the name, the bars, the speed now and the icon need") {
  CHECK(AltoTitleLayout::lengthFor(NAME, 600) == 6 + 100 + 6 + 168 + 24);
}

TEST_CASE("AltoTitleLayout leaves out the bars where they do not fit, and is never longer than there is") {
  CHECK(AltoTitleLayout::lengthFor(NAME, 303) == 6 + 100 + 6 + 44 + 24);
  CHECK(AltoTitleLayout::lengthFor(NAME, 120) == 120);
}

TEST_CASE("AltoTitleLayout puts the name first, then the bars and the speed now on their plate, and the icon at the end") {
  const AltoTitleLayout layout(PageSize(304, THICKNESS), NAME);

  CHECK(layout.nameFrame() == PageRect(6, 0, 100, 20));
  CHECK(layout.speedFrame() == PageRect(112, 0, 168, 20));
  CHECK(layout.showsBars());
  CHECK(layout.barsFrame() == PageRect(5, 1, 119, 18));
  CHECK(layout.figureFrame() == PageRect(129, 0, 34, 20));
  CHECK(layout.aloneFrame() == PageRect(280, 0, 24, 20));
}

TEST_CASE("AltoTitleLayout of a title too short for the bars keeps the whole name and the speed now") {
  const AltoTitleLayout layout(PageSize(180, THICKNESS), NAME);

  CHECK_FALSE(layout.showsBars());
  CHECK(layout.nameFrame() == PageRect(6, 0, 100, 20));
  CHECK(layout.speedFrame() == PageRect(112, 0, 44, 20));
  CHECK(layout.figureFrame() == PageRect(5, 0, 34, 20));
  CHECK(layout.aloneFrame() == PageRect(156, 0, 24, 20));
}

TEST_CASE("AltoTitleLayout cuts the name, not the speed, in a title shorter than both") {
  const AltoTitleLayout layout(PageSize(120, THICKNESS), NAME);

  CHECK(layout.nameFrame() == PageRect(6, 0, 40, 20));
  CHECK(layout.speedFrame() == PageRect(52, 0, 44, 20));
}
