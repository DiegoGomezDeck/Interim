#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "RightPanelLayout.hpp"


static const PageRect AREA(0, 0, 176, 1000);

TEST_CASE("RightPanelLayout puts the Runs button in a strip across the top of the area") {
  CHECK(RightPanelLayout(AREA).runsButtonFrame() == PageRect(8, 8, 160, 44));
}

TEST_CASE("RightPanelLayout leaves the mouse buttons the area below the Runs button") {
  CHECK(RightPanelLayout(AREA).mouseButtonsArea() == PageRect(0, 52, 176, 948));
}

TEST_CASE("RightPanelLayout places both in an area anywhere on the page") {
  const RightPanelLayout layout(PageRect(20, 30, 176, 1000));
  CHECK(layout.runsButtonFrame() == PageRect(28, 38, 160, 44));
  CHECK(layout.mouseButtonsArea() == PageRect(20, 82, 176, 948));
}
