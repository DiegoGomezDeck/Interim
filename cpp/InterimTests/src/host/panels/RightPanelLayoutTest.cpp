#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/RightPanelLayout.hpp"


static const PageRect AREA(0, 0, 176, 1000);

TEST_CASE("RightPanelLayout puts the Runs button in a strip across the top of the area") {
  CHECK(RightPanelLayout(AREA).runsButtonFrame() == PageRect(8, 8, 160, 44));
}

TEST_CASE("RightPanelLayout gives the info of the run the room under the Runs button down to the bottom of the area, within the margin of the Runs button") {
  CHECK(RightPanelLayout(AREA).infoFrame() == PageRect(8, 60, 160, 932));
}

TEST_CASE("RightPanelLayout places both in an area anywhere on the page") {
  const RightPanelLayout layout(PageRect(20, 30, 176, 1000));
  CHECK(layout.runsButtonFrame() == PageRect(28, 38, 160, 44));
  CHECK(layout.infoFrame() == PageRect(28, 90, 160, 932));
}

TEST_CASE("RightPanelLayout gives the printer of a run that prints on the Dover a strip of 200 points across the bottom of the area, and the info the room between the Runs button and it, within the same margins") {
  const RightPanelLayout layout(PageRect(20, 30, 176, 1000));
  CHECK(layout.printerFrame() == PageRect(28, 822, 160, 200));
  CHECK(layout.infoFrameAbovePrinter() == PageRect(28, 90, 160, 724));
}
