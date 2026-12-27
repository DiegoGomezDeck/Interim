#include "doctest.h"

#include "host/room/ArrangementPages.hpp"
#include "room/OverviewArrangement.hpp"


TEST_CASE("OverviewArrangement shows two Altos side by side on a wide page, with even black gaps and the titles above") {
  const ScreenPlacement placement = OverviewArrangement(IPAD_LANDSCAPE, 2).placement();
  CHECK(!placement.hasTurnedTitle(0));
  CHECK(isAt(placement.frameOf(0), 19.00, 38.00, 568.50, 758.00));
  CHECK(isAt(placement.frameOf(1), 606.50, 38.00, 568.50, 758.00));
}

TEST_CASE("OverviewArrangement shows three Altos in a row, with even gaps") {
  const ScreenPlacement placement = OverviewArrangement(IPAD_LANDSCAPE, 3).placement();
  CHECK(!placement.hasTurnedTitle(0));
  CHECK(isAt(placement.frameOf(0), 8.00, 158.78, 387.33, 516.44));
  CHECK(isAt(placement.frameOf(1), 403.33, 158.78, 387.33, 516.44));
  CHECK(isAt(placement.frameOf(2), 798.67, 158.78, 387.33, 516.44));
}

TEST_CASE("OverviewArrangement shows four Altos in a row on a wide page, the titles above, as two rows with turned titles show them hardly larger") {
  const ScreenPlacement placement = OverviewArrangement(IPAD_LANDSCAPE, 4).placement();
  CHECK(!placement.hasTurnedTitle(0));
  CHECK(isAt(placement.frameOf(0), 8.00, 224.67, 288.50, 384.67));
  CHECK(isAt(placement.frameOf(1), 304.50, 224.67, 288.50, 384.67));
  CHECK(isAt(placement.frameOf(2), 601.00, 224.67, 288.50, 384.67));
  CHECK(isAt(placement.frameOf(3), 897.50, 224.67, 288.50, 384.67));
  const ScreenPlacement aboveTheHomeIndicator = OverviewArrangement(AltoPage(PageRect(0, 0, 1194, 814), ALTO, 2), 4).placement();
  CHECK(!aboveTheHomeIndicator.hasTurnedTitle(0));
  CHECK(aboveTheHomeIndicator.zoom() == placement.zoom());
}

TEST_CASE("OverviewArrangement changes the rows for turned titles that show the Altos much larger") {
  const ScreenPlacement placement = OverviewArrangement(AltoPage(PageRect(0, 0, 1024, 1366), ALTO, 2), 6).placement();
  CHECK(placement.hasTurnedTitle(0));
  CHECK(placement.frameOf(0).minY() < placement.frameOf(2).minY());
  CHECK(placement.frameOf(2).minY() < placement.frameOf(4).minY());
}

TEST_CASE("OverviewArrangement shows five Altos in rows of three and two, the longer row above, each row spread on the page, the titles turned because that keeps whole pixels") {
  const ScreenPlacement placement = OverviewArrangement(IPAD_LANDSCAPE, 5).placement();
  CHECK(placement.hasTurnedTitle(0));
  CHECK(isAt(placement.frameOf(0), 71.25, 8.67, 303.00, 404.00));
  CHECK(isAt(placement.frameOf(1), 445.50, 8.67, 303.00, 404.00));
  CHECK(isAt(placement.frameOf(2), 819.75, 8.67, 303.00, 404.00));
  CHECK(isAt(placement.frameOf(3), 196.00, 421.33, 303.00, 404.00));
  CHECK(isAt(placement.frameOf(4), 695.00, 421.33, 303.00, 404.00));
}

TEST_CASE("OverviewArrangement shows two Altos one over the other on a tall page, the titles turned because that shows them larger") {
  const ScreenPlacement placement = OverviewArrangement(IPAD_MINI_PORTRAIT, 2).placement();
  CHECK(placement.hasTurnedTitle(0));
  CHECK(isAt(placement.frameOf(0), 164.00, 8.00, 415.88, 554.50));
  CHECK(isAt(placement.frameOf(1), 164.00, 570.50, 415.88, 554.50));
}

TEST_CASE("OverviewArrangement shows two rows of two and one on a tall page") {
  const ScreenPlacement placement = OverviewArrangement(IPHONE_PORTRAIT, 3).placement();
  CHECK(!placement.hasTurnedTitle(0));
  CHECK(isAt(placement.frameOf(0), 8.00, 148.00, 184.50, 246.00));
  CHECK(isAt(placement.frameOf(1), 200.50, 148.00, 184.50, 246.00));
  CHECK(isAt(placement.frameOf(2), 104.25, 483.00, 184.50, 246.00));
}

TEST_CASE("OverviewArrangement shows five Altos in one row on a low page") {
  const ScreenPlacement placement = OverviewArrangement(IPHONE_LANDSCAPE, 5).placement();
  CHECK(!placement.hasTurnedTitle(0));
  CHECK(isAt(placement.frameOf(0), 67.00, 94.53, 137.20, 182.93));
  CHECK(isAt(placement.frameOf(1), 212.20, 94.53, 137.20, 182.93));
  CHECK(isAt(placement.frameOf(2), 357.40, 94.53, 137.20, 182.93));
  CHECK(isAt(placement.frameOf(3), 502.60, 94.53, 137.20, 182.93));
  CHECK(isAt(placement.frameOf(4), 647.80, 94.53, 137.20, 182.93));
}
