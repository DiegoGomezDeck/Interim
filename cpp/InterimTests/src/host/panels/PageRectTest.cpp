#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"


TEST_CASE("PageRect tells its edges and its middle, y growing downwards as on a page") {
  const PageRect rect(10, 20, 100, 50);
  CHECK(rect.minX() == 10);
  CHECK(rect.minY() == 20);
  CHECK(rect.maxX() == 110);
  CHECK(rect.maxY() == 70);
  CHECK(rect.midX() == 60);
  CHECK(rect.midY() == 45);
  CHECK(rect.width() == 100);
  CHECK(rect.height() == 50);
}

TEST_CASE("PageRect is placed at a corner with a size") {
  CHECK(PageRect(PagePoint(10, 20), PageSize(100, 50)) == PageRect(10, 20, 100, 50));
  CHECK(PageRect(10, 20, 100, 50).size().width() == 100);
  CHECK(PageRect(10, 20, 100, 50).size().height() == 50);
}

TEST_CASE("PageRect is equal to another with the same corner and size only") {
  CHECK(PageRect(1, 2, 3, 4) == PageRect(1, 2, 3, 4));
  CHECK_FALSE(PageRect(1, 2, 3, 4) == PageRect(0, 2, 3, 4));
  CHECK_FALSE(PageRect(1, 2, 3, 4) == PageRect(1, 0, 3, 4));
  CHECK_FALSE(PageRect(1, 2, 3, 4) == PageRect(1, 2, 0, 4));
  CHECK_FALSE(PageRect(1, 2, 3, 4) == PageRect(1, 2, 3, 0));
}

TEST_CASE("PageRect contains the points from its top left corner up to, not including, its bottom right edges") {
  const PageRect rect(10, 20, 100, 50);
  CHECK(rect.contains(PagePoint(10, 20)));
  CHECK(rect.contains(PagePoint(109.5, 69.5)));
  CHECK_FALSE(rect.contains(PagePoint(110, 40)));
  CHECK_FALSE(rect.contains(PagePoint(50, 70)));
  CHECK_FALSE(rect.contains(PagePoint(9.5, 40)));
  CHECK_FALSE(rect.contains(PagePoint(50, 19.5)));
}

TEST_CASE("PagePoint is equal to another at the same place only") {
  CHECK(PagePoint(1, 2) == PagePoint(1, 2));
  CHECK_FALSE(PagePoint(1, 2) == PagePoint(0, 2));
  CHECK_FALSE(PagePoint(1, 2) == PagePoint(1, 0));
}

TEST_CASE("PageRect meets another one that takes part of its place, and not one that only touches it") {
  const PageRect rect(10, 10, 20, 20);
  CHECK(rect.meets(PageRect(29, 29, 20, 20)));
  CHECK(rect.meets(PageRect(0, 15, 100, 5)));
  CHECK_FALSE(rect.meets(PageRect(30, 10, 20, 20)));
  CHECK_FALSE(rect.meets(PageRect(10, 0, 20, 10)));
}
