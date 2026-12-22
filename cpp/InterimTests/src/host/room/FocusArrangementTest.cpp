#include "doctest.h"

#include "host/room/ArrangementPages.hpp"
#include "room/FocusArrangement.hpp"
#include "screen/AntialiasedScaling.hpp"
#include "screen/PixelPerfectScaling.hpp"


static const AntialiasedScaling  FILL;
static const PixelPerfectScaling WHOLE_PIXELS;

TEST_CASE("FocusArrangement shows the focused Alto as large as the page allows and the other in the space left below, at least 100 points tall") {
  const ScreenPlacement placement = FocusArrangement(IPAD_PORTRAIT, 2, 1, FILL).placement();
  CHECK(placement.hasTurnedTitles());
  CHECK(isAt(placement.frameOf(0), 373.25, 1069.33, 87.50, 116.67));
  CHECK(isAt(placement.frameOf(1), 22.00, 8.00, 790.00, 1053.33));
}

TEST_CASE("FocusArrangement shows the focused Alto at the largest whole scale, the others larger in the space that leaves") {
  const ScreenPlacement placement = FocusArrangement(IPAD_PORTRAIT, 3, 1, WHOLE_PIXELS).placement();
  CHECK(!placement.hasTurnedTitles());
  CHECK(isAt(placement.frameOf(0), 118.00, 852.00, 240.00, 320.00));
  CHECK(isAt(placement.frameOf(1), 114.00, 22.00, 606.00, 808.00));
  CHECK(isAt(placement.frameOf(2), 476.00, 852.00, 240.00, 320.00));
}

TEST_CASE("FocusArrangement shows the others at the right when that leaves the focused one larger, in two rows") {
  const ScreenPlacement placement = FocusArrangement(IPAD_LANDSCAPE, 3, 1, FILL).placement();
  CHECK(placement.hasTurnedTitles());
  CHECK(isAt(placement.frameOf(0), 796.00, 8.67, 303.00, 404.00));
  CHECK(isAt(placement.frameOf(1), 95.00, 13.00, 606.00, 808.00));
  CHECK(isAt(placement.frameOf(2), 796.00, 421.33, 303.00, 404.00));
}

TEST_CASE("FocusArrangement shows four others at the right in two rows of two") {
  const ScreenPlacement placement = FocusArrangement(IPAD_LANDSCAPE, 5, 1, FILL).placement();
  CHECK(placement.hasTurnedTitles());
  CHECK(isAt(placement.frameOf(0), 650.00, 55.78, 250.00, 333.33));
  CHECK(isAt(placement.frameOf(1), 22.00, 13.00, 606.00, 808.00));
  CHECK(isAt(placement.frameOf(2), 922.00, 55.78, 250.00, 333.33));
  CHECK(isAt(placement.frameOf(3), 650.00, 444.89, 250.00, 333.33));
  CHECK(isAt(placement.frameOf(4), 922.00, 444.89, 250.00, 333.33));
}

TEST_CASE("FocusArrangement shows the others at the right of a tall page when they are larger there") {
  const ScreenPlacement placement = FocusArrangement(IPAD_PORTRAIT, 5, 1, WHOLE_PIXELS).placement();
  CHECK(!placement.hasTurnedTitles());
  CHECK(isAt(placement.frameOf(0), 622.50, 22.00, 203.25, 271.00));
  CHECK(isAt(placement.frameOf(1), 8.25, 193.00, 606.00, 808.00));
  CHECK(isAt(placement.frameOf(2), 622.50, 315.00, 203.25, 271.00));
  CHECK(isAt(placement.frameOf(3), 622.50, 608.00, 203.25, 271.00));
  CHECK(isAt(placement.frameOf(4), 622.50, 901.00, 203.25, 271.00));
}

TEST_CASE("FocusArrangement shows the only Alto of a room in the middle") {
  const ScreenPlacement placement = FocusArrangement(WEB_RETINA, 1, 0, FILL).placement();
  CHECK(!placement.hasTurnedTitles());
  CHECK(isAt(placement.frameOf(0), 227.00, 70.00, 606.00, 808.00));
}

TEST_CASE("FocusArrangement shows the others in rows of two and two below on a phone") {
  const ScreenPlacement placement = FocusArrangement(IPHONE_PORTRAIT, 5, 1, WHOLE_PIXELS).placement();
  CHECK(!placement.hasTurnedTitles());
  CHECK(isAt(placement.frameOf(0), 30.58, 372.33, 150.62, 200.83));
  CHECK(isAt(placement.frameOf(1), 95.50, 81.00, 202.00, 269.33));
  CHECK(isAt(placement.frameOf(2), 211.79, 372.33, 150.62, 200.83));
  CHECK(isAt(placement.frameOf(3), 30.58, 595.17, 150.62, 200.83));
  CHECK(isAt(placement.frameOf(4), 211.79, 595.17, 150.62, 200.83));
}

TEST_CASE("FocusArrangement shows the others in a row below on a phone") {
  const ScreenPlacement placement = FocusArrangement(IPHONE_PORTRAIT, 5, 1, FILL).placement();
  CHECK(!placement.hasTurnedTitles());
  CHECK(isAt(placement.frameOf(0), 8.00, 654.11, 88.25, 117.67));
  CHECK(isAt(placement.frameOf(1), 8.00, 105.22, 377.00, 502.67));
  CHECK(isAt(placement.frameOf(2), 104.25, 654.11, 88.25, 117.67));
  CHECK(isAt(placement.frameOf(3), 200.50, 654.11, 88.25, 117.67));
  CHECK(isAt(placement.frameOf(4), 296.75, 654.11, 88.25, 117.67));
}

TEST_CASE("FocusArrangement shows the others beside the focused on a low phone page") {
  const ScreenPlacement placement = FocusArrangement(IPHONE_LANDSCAPE, 3, 1, FILL).placement();
  CHECK(placement.hasTurnedTitles());
  CHECK(isAt(placement.frameOf(0), 370.00, 59.67, 189.50, 252.67));
  CHECK(isAt(placement.frameOf(1), 81.00, 8.00, 267.00, 356.00));
  CHECK(isAt(placement.frameOf(2), 581.50, 59.67, 189.50, 252.67));
}

TEST_CASE("FocusArrangement still shows every Alto of a room of forty inside the page, none over another") {
  const ScreenPlacement placement = FocusArrangement(IPAD_LANDSCAPE, 40, 0, FILL).placement();
  for (int machine = 0; machine < 40; machine++) {
    const PageRect frame = placement.frameOf(machine);
    CHECK(frame.width() > 0);
    CHECK(frame.minX() >= 0);
    CHECK(frame.minY() >= 0);
    CHECK(frame.maxX() <= 1194);
    CHECK(frame.maxY() <= 834);
    CHECK(placement.machineAt(PagePoint(frame.midX(), frame.midY())) == machine);
  }
}

TEST_CASE("FocusArrangement leaves out the others on a page too small for its gaps") {
  const ScreenPlacement placement = FocusArrangement(AltoPage(PageRect(0, 0, 10, 10), ALTO, 1), 2, 0, FILL).placement();
  CHECK(placement.frameOf(0).width() == 0);
  CHECK_FALSE(placement.shows(1));
}
