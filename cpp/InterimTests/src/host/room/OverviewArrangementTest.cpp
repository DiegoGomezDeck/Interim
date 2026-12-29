#include "doctest.h"

#include "fakes/SameScreens.hpp"
#include "host/room/ArrangementPages.hpp"
#include "room/OverviewArrangement.hpp"


TEST_CASE("OverviewArrangement shows two Altos side by side on a wide page, with even black gaps and the titles above") {
  const ScreenPlacement placement = OverviewArrangement(IPAD_LANDSCAPE, 2).placement();
  CHECK(!placement.hasTurnedTitle(0));
  CHECK(isAt(placement.frameOf(0), 19.00, 57.00, 568.50, 758.00));
  CHECK(isAt(placement.frameOf(1), 606.50, 57.00, 568.50, 758.00));
}

TEST_CASE("OverviewArrangement shows three Altos in a row, with even gaps") {
  const ScreenPlacement placement = OverviewArrangement(IPAD_LANDSCAPE, 3).placement();
  CHECK(!placement.hasTurnedTitle(0));
  CHECK(isAt(placement.frameOf(0), 8.00, 178.00, 387.33, 516.44));
  CHECK(isAt(placement.frameOf(1), 403.50, 178.00, 387.33, 516.44));
  CHECK(isAt(placement.frameOf(2), 798.50, 178.00, 387.33, 516.44));
}

TEST_CASE("OverviewArrangement shows four Altos in a row on a wide page, the titles above, as two rows with turned titles show them hardly larger") {
  const ScreenPlacement placement = OverviewArrangement(IPAD_LANDSCAPE, 4).placement();
  CHECK(!placement.hasTurnedTitle(0));
  CHECK(isAt(placement.frameOf(0), 8.00, 243.50, 288.50, 384.67));
  CHECK(isAt(placement.frameOf(1), 304.50, 243.50, 288.50, 384.67));
  CHECK(isAt(placement.frameOf(2), 601.00, 243.50, 288.50, 384.67));
  CHECK(isAt(placement.frameOf(3), 897.50, 243.50, 288.50, 384.67));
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
  CHECK(isAt(placement.frameOf(0), 81.00, 8.50, 303.00, 404.00));
  CHECK(isAt(placement.frameOf(1), 464.50, 8.50, 303.00, 404.00));
  CHECK(isAt(placement.frameOf(2), 848.50, 8.50, 303.00, 404.00));
  CHECK(isAt(placement.frameOf(3), 208.50, 421.50, 303.00, 404.00));
  CHECK(isAt(placement.frameOf(4), 720.50, 421.50, 303.00, 404.00));
}

TEST_CASE("OverviewArrangement shows two Altos one over the other on a tall page, the titles turned because that shows them larger") {
  const ScreenPlacement placement = OverviewArrangement(IPAD_MINI_PORTRAIT, 2).placement();
  CHECK(placement.hasTurnedTitle(0));
  CHECK(isAt(placement.frameOf(0), 183.00, 8.00, 415.88, 554.50));
  CHECK(isAt(placement.frameOf(1), 183.00, 570.50, 415.88, 554.50));
}

TEST_CASE("OverviewArrangement shows two rows of two and one on a tall page") {
  const ScreenPlacement placement = OverviewArrangement(IPHONE_PORTRAIT, 3).placement();
  CHECK(!placement.hasTurnedTitle(0));
  CHECK(isAt(placement.frameOf(0), 8.00, 160.67, 184.50, 246.00));
  CHECK(isAt(placement.frameOf(1), 200.67, 160.67, 184.50, 246.00));
  CHECK(isAt(placement.frameOf(2), 104.33, 508.33, 184.50, 246.00));
}

TEST_CASE("OverviewArrangement shows five Altos in one row on a low page") {
  const ScreenPlacement placement = OverviewArrangement(IPHONE_LANDSCAPE, 5).placement();
  CHECK(!placement.hasTurnedTitle(0));
  CHECK(isAt(placement.frameOf(0), 67.00, 113.67, 137.20, 182.93));
  CHECK(isAt(placement.frameOf(1), 212.33, 113.67, 137.20, 182.93));
  CHECK(isAt(placement.frameOf(2), 357.33, 113.67, 137.20, 182.93));
  CHECK(isAt(placement.frameOf(3), 502.67, 113.67, 137.20, 182.93));
  CHECK(isAt(placement.frameOf(4), 647.67, 113.67, 137.20, 182.93));
}

TEST_CASE("OverviewArrangement leaves in each row a lane above the titles and another below the screens, which moves the Altos but makes them smaller only where the page is low") {
  const ScreenPlacement four = OverviewArrangement(IPAD_LANDSCAPE, 4, RowLanes(34, 70, 0)).placement();
  CHECK(isAt(four.frameOf(0), 8.00, 225.50, 288.50, 384.67));
  const ScreenPlacement two = OverviewArrangement(IPAD_LANDSCAPE, 2, RowLanes(34, 70, 0)).placement();
  CHECK(two.titleOf(0).minY() >= 34);
  CHECK(two.frameOf(0).maxY() <= 834 - 70);
  CHECK(two.zoom() < OverviewArrangement(IPAD_LANDSCAPE, 2).placement().zoom());
}

TEST_CASE("OverviewArrangement leaves the lane beside each screen free, inside the page") {
  const ScreenPlacement two = OverviewArrangement(IPAD_LANDSCAPE, 2, RowLanes(0, 0, 52)).placement();
  CHECK(two.frameOf(0).maxX() + 52 <= two.titleOf(1).minX());
  CHECK(two.frameOf(1).maxX() + 52 <= IPAD_LANDSCAPE.rect().maxX());
}
