#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/RightPanelLayout.hpp"


static const double WIDTH        = 399;
static const int    ONE_ALTO     = 5;
static const int    SEVERAL      = 6;
static const int    WITH_A_STORY = 7;
static const double IPHONE_WIDTH = 333;

TEST_CASE("RightPanelLayout heads the panel with the button that closes it, at the left, and the name of the room") {
  const RightPanelLayout layout(WIDTH, ONE_ALTO);
  CHECK(layout.closeFrame() == PageRect(0, 6, 44, 44));
  CHECK(layout.nameFrame() == PageRect(48, 6, 343, 44));
}

TEST_CASE("RightPanelLayout paints its header as wide as the panel, its grip included") {
  CHECK(RightPanelLayout(WIDTH, ONE_ALTO).headerFrame() == PageRect(-18, 0, 417, 122));
}

TEST_CASE("RightPanelLayout shares the row under the name between up to five tiles") {
  const RightPanelLayout three(WIDTH, 3);
  CHECK(three.tileFrame(0) == PageRect(0, 56, 379.0 / 3, 56));
  CHECK(three.tileFrame(2).maxX() == doctest::Approx(391));
  const RightPanelLayout five(WIDTH, ONE_ALTO);
  CHECK(five.tileFrame(0) == PageRect(0, 56, 73.4, 56));
  CHECK(five.tileFrame(4).maxX() == doctest::Approx(391));
}

TEST_CASE("RightPanelLayout puts more than five tiles in two rows, each as wide as the panel, the first one with the odd tile") {
  const RightPanelLayout six(WIDTH, SEVERAL);
  CHECK(six.tileFrame(2).maxX() == doctest::Approx(391));
  CHECK(six.tileFrame(3) == PageRect(0, 118, 379.0 / 3, 56));
  const RightPanelLayout seven(WIDTH, WITH_A_STORY);
  CHECK(seven.tileFrame(3).maxX() == doctest::Approx(391));
  CHECK(seven.tileFrame(4) == PageRect(0, 118, 379.0 / 3, 56));
  CHECK(seven.headerFrame() == PageRect(-18, 0, 417, 184));
}

TEST_CASE("RightPanelLayout gives each tile of an iPhone more than a finger") {
  CHECK(RightPanelLayout(IPHONE_WIDTH, ONE_ALTO).tileFrame(4).width() > 44);
  CHECK(RightPanelLayout(IPHONE_WIDTH, WITH_A_STORY).tileFrame(0).width() > 44);
}

TEST_CASE("RightPanelLayout leaves to the parts the rest of the panel, within its margins") {
  CHECK(RightPanelLayout(WIDTH, ONE_ALTO).partsArea(1194) == PageRect(0, 130, 391, 1056));
}
