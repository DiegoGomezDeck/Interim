#include "doctest.h"

#include "host/room/ArrangementPages.hpp"
#include "room/OverviewArrangement.hpp"


TEST_CASE("OverviewArrangement shows two Altos side by side on a wide page, with even black gaps and the titles above") {
  const ScreenPlacement placement = OverviewArrangement(IPAD_LANDSCAPE, 2).placement();
  CHECK(!placement.hasTurnedTitles());
  CHECK(isAt(placement.frameOf(0), 8.00, 27.00, 585.00, 780.00));
  CHECK(isAt(placement.frameOf(1), 601.00, 27.00, 585.00, 780.00));
}

TEST_CASE("OverviewArrangement shows three Altos in a row, with even gaps") {
  const ScreenPlacement placement = OverviewArrangement(IPAD_LANDSCAPE, 3).placement();
  CHECK(!placement.hasTurnedTitles());
  CHECK(isAt(placement.frameOf(0), 8.00, 158.78, 387.33, 516.44));
  CHECK(isAt(placement.frameOf(1), 403.33, 158.78, 387.33, 516.44));
  CHECK(isAt(placement.frameOf(2), 798.67, 158.78, 387.33, 516.44));
}

TEST_CASE("OverviewArrangement shows five Altos in rows of three and two, the longer row above, each row spread on the page, the titles turned because that keeps whole pixels") {
  const ScreenPlacement placement = OverviewArrangement(IPAD_LANDSCAPE, 5).placement();
  CHECK(placement.hasTurnedTitles());
  CHECK(isAt(placement.frameOf(0), 71.25, 8.67, 303.00, 404.00));
  CHECK(isAt(placement.frameOf(1), 445.50, 8.67, 303.00, 404.00));
  CHECK(isAt(placement.frameOf(2), 819.75, 8.67, 303.00, 404.00));
  CHECK(isAt(placement.frameOf(3), 196.00, 421.33, 303.00, 404.00));
  CHECK(isAt(placement.frameOf(4), 695.00, 421.33, 303.00, 404.00));
}

TEST_CASE("OverviewArrangement shows two Altos one over the other on a tall page, the titles turned because that shows them larger") {
  const ScreenPlacement placement = OverviewArrangement(IPAD_PORTRAIT, 2).placement();
  CHECK(placement.hasTurnedTitles());
  CHECK(isAt(placement.frameOf(0), 197.62, 8.00, 438.75, 585.00));
  CHECK(isAt(placement.frameOf(1), 197.62, 601.00, 438.75, 585.00));
}

TEST_CASE("OverviewArrangement shows two rows of two and one on a tall page") {
  const ScreenPlacement placement = OverviewArrangement(IPHONE_PORTRAIT, 3).placement();
  CHECK(!placement.hasTurnedTitles());
  CHECK(isAt(placement.frameOf(0), 8.00, 148.00, 184.50, 246.00));
  CHECK(isAt(placement.frameOf(1), 200.50, 148.00, 184.50, 246.00));
  CHECK(isAt(placement.frameOf(2), 104.25, 483.00, 184.50, 246.00));
}

TEST_CASE("OverviewArrangement shows five Altos in one row on a low page") {
  const ScreenPlacement placement = OverviewArrangement(IPHONE_LANDSCAPE, 5).placement();
  CHECK(!placement.hasTurnedTitles());
  CHECK(isAt(placement.frameOf(0), 67.00, 94.53, 137.20, 182.93));
  CHECK(isAt(placement.frameOf(1), 212.20, 94.53, 137.20, 182.93));
  CHECK(isAt(placement.frameOf(2), 357.40, 94.53, 137.20, 182.93));
  CHECK(isAt(placement.frameOf(3), 502.60, 94.53, 137.20, 182.93));
  CHECK(isAt(placement.frameOf(4), 647.80, 94.53, 137.20, 182.93));
}
