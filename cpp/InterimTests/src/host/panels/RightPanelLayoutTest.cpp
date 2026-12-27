#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/RightPanelLayout.hpp"


static const double WIDTH        = 399;
static const int    ONE_ALTO     = 3;
static const int    SEVERAL      = 4;
static const int    WITH_A_STORY = 5;
static const double IPHONE_WIDTH = 333;

TEST_CASE("RightPanelLayout heads the panel with the button that closes it, at the left, and the name of the room") {
  const RightPanelLayout layout(WIDTH, ONE_ALTO);
  CHECK(layout.closeFrame() == PageRect(0, 6, 44, 44));
  CHECK(layout.nameFrame() == PageRect(48, 6, 343, 44));
}

TEST_CASE("RightPanelLayout paints its header as wide as the panel, its grip included") {
  CHECK(RightPanelLayout(WIDTH, ONE_ALTO).headerFrame() == PageRect(-18, 0, 417, 122));
}

TEST_CASE("RightPanelLayout shares the row under the name between its tiles, whatever their number") {
  const RightPanelLayout three(WIDTH, ONE_ALTO);
  CHECK(three.tileFrame(0) == PageRect(0, 56, 379.0 / 3, 56));
  CHECK(three.tileFrame(2).maxX() == doctest::Approx(391));
  const RightPanelLayout four(WIDTH, SEVERAL);
  CHECK(four.tileFrame(0) == PageRect(0, 56, 93.25, 56));
  CHECK(four.tileFrame(1) == PageRect(99.25, 56, 93.25, 56));
}

TEST_CASE("RightPanelLayout gives the five tiles of a room with a story on an iPhone more than a finger each") {
  CHECK(RightPanelLayout(IPHONE_WIDTH, WITH_A_STORY).tileFrame(4).width() > 44);
}

TEST_CASE("RightPanelLayout leaves to the parts the rest of the panel, within its margins") {
  CHECK(RightPanelLayout(WIDTH, ONE_ALTO).partsArea(1194) == PageRect(0, 130, 391, 1056));
}
