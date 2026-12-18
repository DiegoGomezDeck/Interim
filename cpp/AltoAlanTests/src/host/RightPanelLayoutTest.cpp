#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "RightPanelLayout.hpp"


static const PageRect AREA(0, 0, 176, 1000);

TEST_CASE("RightPanelLayout puts the Runs button in a strip across the top of the area") {
  CHECK(RightPanelLayout(AREA).runsButtonFrame() == PageRect(8, 8, 160, 44));
}

TEST_CASE("RightPanelLayout gives the mouse buttons a strip across the bottom of the area, tall enough for keys of 64 points") {
  CHECK(RightPanelLayout(AREA).mouseButtonsArea() == PageRect(0, 920, 176, 80));
}

TEST_CASE("RightPanelLayout gives the info of the run the room between the Runs button and the mouse buttons, within the margin of the Runs button") {
  CHECK(RightPanelLayout(AREA).infoFrame() == PageRect(8, 60, 160, 860));
}

TEST_CASE("RightPanelLayout places all three in an area anywhere on the page") {
  const RightPanelLayout layout(PageRect(20, 30, 176, 1000));
  CHECK(layout.runsButtonFrame() == PageRect(28, 38, 160, 44));
  CHECK(layout.infoFrame() == PageRect(28, 90, 160, 860));
  CHECK(layout.mouseButtonsArea() == PageRect(20, 950, 176, 80));
}
