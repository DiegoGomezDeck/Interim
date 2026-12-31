#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/AltoTitleLayout.hpp"


static const double NAME      = 100;
static const double THICKNESS = 38;

TEST_CASE("AltoTitleLayout puts the name at the start of the title, and at its end the speed, on a plate of its own, and a button a finger wide") {
  const AltoTitleLayout layout(PageSize(606, THICKNESS), NAME);
  CHECK(layout.nameFrame() == PageRect(10, 0, 366, 38));
  CHECK(layout.speedFrame() == PageRect(386, 5, 176, 28));
  CHECK(layout.barsFrame() == PageRect(8, 7, 119, 14));
  CHECK(layout.figureFrame() == PageRect(133, 0, 35, 28));
  CHECK(layout.aloneFrame() == PageRect(562, 0, 44, 38));
}

TEST_CASE("AltoTitleLayout has as many bars as fit after the name, up to 40") {
  CHECK(AltoTitleLayout(PageSize(606, THICKNESS), NAME).bars() == 40);
  CHECK(AltoTitleLayout(PageSize(370, THICKNESS), 130).bars() == 40);
  CHECK(AltoTitleLayout(PageSize(370, THICKNESS), 131).bars() == 39);
  CHECK(AltoTitleLayout(PageSize(360, THICKNESS), 250).bars() == 0);
}

TEST_CASE("AltoTitleLayout with no room for a bar keeps the speed now and cuts the name") {
  const AltoTitleLayout layout(PageSize(360, THICKNESS), 250);
  CHECK(layout.barsFrame().width() == 0);
  CHECK(layout.speedFrame() == PageRect(265, 5, 51, 28));
  CHECK(layout.nameFrame() == PageRect(10, 0, 245, 38));
}

TEST_CASE("AltoTitleLayout shows the speed in the title of each Alto of a room of six, with the bars that fit after the name") {
  const AltoTitleLayout layout(PageSize(261, THICKNESS), 111);
  CHECK(layout.showsTheSpeed());
  CHECK(layout.bars() == 10);
  CHECK(layout.nameFrame() == PageRect(10, 0, 111, 38));
  CHECK(layout.speedFrame() == PageRect(131, 5, 86, 28));
  CHECK(layout.aloneFrame() == PageRect(217, 0, 44, 38));
}

TEST_CASE("AltoTitleLayout leaves the speed out of a title no longer than 220 points, which gives its room to the name") {
  CHECK(AltoTitleLayout(PageSize(221, THICKNESS), NAME).showsTheSpeed());
  const AltoTitleLayout layout(PageSize(220, THICKNESS), NAME);
  CHECK_FALSE(layout.showsTheSpeed());
  CHECK(layout.speedFrame().width() == 0);
  CHECK(layout.showsTheIcons());
  CHECK(layout.nameFrame() == PageRect(10, 0, 156, 38));
  CHECK(layout.aloneFrame() == PageRect(176, 0, 44, 38));
}

TEST_CASE("AltoTitleLayout of a thumbnail has only the name") {
  const AltoTitleLayout layout(PageSize(112, THICKNESS), NAME);
  CHECK_FALSE(layout.showsTheSpeed());
  CHECK_FALSE(layout.showsTheIcons());
  CHECK(layout.nameFrame() == PageRect(4, 0, 104, 38));
  CHECK(layout.aloneFrame().width() == 0);
}

TEST_CASE("AltoTitleLayout gives the name two lines in a title no longer than 350 points, after the icon if there is one") {
  CHECK(AltoTitleLayout(PageSize(351, THICKNESS), NAME).nameLines() == 1);
  CHECK(AltoTitleLayout(PageSize(350, THICKNESS), NAME).nameLines() == 2);
  CHECK(AltoTitleLayout(PageSize(220, THICKNESS), NAME).linesFrame() == PageRect(20, 0, 136, 38));
  CHECK(AltoTitleLayout(PageSize(112, THICKNESS), NAME).linesFrame() == PageRect(0, 0, 104, 38));
}

TEST_CASE("AltoTitleLayout puts the border outside the title, but on it where it touches its screen, whose border is there") {
  CHECK(AltoTitleLayout(PageSize(606, THICKNESS), 120).borderFrame(2) == PageRect(-2, -2, 610, 40));
}

TEST_CASE("AltoTitleLayout has a second button before the first in the title of an Alto that can be made larger and smaller, and the speed before both") {
  const AltoTitleLayout layout(PageSize(606, THICKNESS), NAME, true);
  CHECK(layout.aloneFrame() == PageRect(562, 0, 44, 38));
  CHECK(layout.reduceFrame() == PageRect(518, 0, 44, 38));
  CHECK(layout.speedFrame() == PageRect(342, 5, 176, 28));
  CHECK(layout.nameFrame() == PageRect(10, 0, 322, 38));
  CHECK(AltoTitleLayout(PageSize(606, THICKNESS), NAME).reduceFrame().width() == 0);
}
