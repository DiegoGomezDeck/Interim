#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/ButtonRowLayout.hpp"


static const ButtonRowLayout ROW(PageRect(0, 0, 276, 1000), 5, 8);

TEST_CASE("ButtonRowLayout puts its buttons side by side in equal columns, from column 0 at the left, as tall as the area, spacing apart and from its edges") {
  CHECK(ROW.frameOf(0) == PageRect(8, 8, 45.6, 984));
  CHECK(ROW.frameOf(1).minX() == doctest::Approx(61.6));
  CHECK(ROW.frameOf(4).minX() == doctest::Approx(222.4));
  CHECK(ROW.frameOf(4).maxX() == doctest::Approx(268));
}

TEST_CASE("ButtonRowLayout places its buttons from the corner of its area") {
  const ButtonRowLayout row(PageRect(24, 100, 100, 50), 3, 4);
  CHECK(row.frameOf(0) == PageRect(28, 104, 28, 42));
  CHECK(row.frameOf(2) == PageRect(92, 104, 28, 42));
}

TEST_CASE("ButtonRowLayout finds the column of the button under a point") {
  CHECK(ROW.columnAt(PagePoint(30, 500)) == 0);
  CHECK(ROW.columnAt(PagePoint(140, 20)) == 2);
  CHECK(ROW.columnAt(PagePoint(250, 980)) == 4);
}

TEST_CASE("ButtonRowLayout finds no column in the gaps between the buttons or out of its area") {
  CHECK_FALSE(ROW.columnAt(PagePoint(57, 500)).has_value());
  CHECK_FALSE(ROW.columnAt(PagePoint(30, 4)).has_value());
  CHECK_FALSE(ROW.columnAt(PagePoint(300, 500)).has_value());
}
