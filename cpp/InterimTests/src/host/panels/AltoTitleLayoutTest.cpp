#include "panels/AltoTitleLayout.hpp"

#include "doctest.h"


static const double NAME      = 100;
static const double THICKNESS = 20;

TEST_CASE("AltoTitleLayout puts the name at the start of the title, and the bars, the speed now and the icon at its end") {
  const AltoTitleLayout layout(PageSize(404, THICKNESS), NAME);

  CHECK(layout.nameFrame() == PageRect(6, 0, 200, 20));
  CHECK(layout.speedFrame() == PageRect(212, 0, 168, 20));
  CHECK(layout.barsFrame() == PageRect(5, 1, 119, 18));
  CHECK(layout.figureFrame() == PageRect(129, 0, 34, 20));
  CHECK(layout.aloneFrame() == PageRect(380, 0, 24, 20));
}

TEST_CASE("AltoTitleLayout has as many bars as fit after the name, up to 40") {
  CHECK(AltoTitleLayout(PageSize(606, THICKNESS), NAME).bars() == 40);
  CHECK(AltoTitleLayout(PageSize(304, THICKNESS), NAME).bars() == 40);
  CHECK(AltoTitleLayout(PageSize(303, THICKNESS), NAME).bars() == 39);
  CHECK(AltoTitleLayout(PageSize(187, THICKNESS), NAME).bars() == 1);
  CHECK(AltoTitleLayout(PageSize(186, THICKNESS), NAME).bars() == 0);
}

TEST_CASE("AltoTitleLayout keeps the speed now and the icon at the end of the title with fewer bars") {
  const AltoTitleLayout layout(PageSize(290, THICKNESS), 114);

  CHECK(layout.bars() == 30);
  CHECK(layout.speedFrame() == PageRect(128, 0, 138, 20));
  CHECK(layout.barsFrame() == PageRect(5, 1, 89, 18));
  CHECK(layout.figureFrame() == PageRect(99, 0, 34, 20));
  CHECK(layout.aloneFrame() == PageRect(266, 0, 24, 20));
}

TEST_CASE("AltoTitleLayout of a title too short for a bar keeps the whole name and the speed now") {
  const AltoTitleLayout layout(PageSize(180, THICKNESS), NAME);

  CHECK(layout.nameFrame() == PageRect(6, 0, 100, 20));
  CHECK(layout.speedFrame() == PageRect(112, 0, 44, 20));
  CHECK(layout.barsFrame().width() == 0);
  CHECK(layout.figureFrame() == PageRect(5, 0, 34, 20));
  CHECK(layout.aloneFrame() == PageRect(156, 0, 24, 20));
}

TEST_CASE("AltoTitleLayout cuts the name, not the speed, in a title shorter than both") {
  const AltoTitleLayout layout(PageSize(120, THICKNESS), NAME);

  CHECK(layout.nameFrame() == PageRect(6, 0, 40, 20));
  CHECK(layout.speedFrame() == PageRect(52, 0, 44, 20));
}
