#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/TrackpadPageLayout.hpp"


static const PageRect IPHONE(0, 59, 440, 863);
static const PageRect OVER_THE_KEYBOARD(0, 59, 440, 599);

TEST_CASE("TrackpadPageLayout puts the mouse buttons and the button of the panel in a row under the trackpad") {
  const TrackpadPageLayout layout(IPHONE, true);
  CHECK(layout.trackpadFrame() == PageRect(12, 71, 416, 767));
  CHECK(layout.mouseButtonsFrame() == PageRect(8, 846, 372, 68));
  CHECK(layout.panelButtonFrame() == PageRect(384, 858, 44, 44));
}

TEST_CASE("TrackpadPageLayout gives the whole page to the trackpad while the keyboard brings its own mouse buttons, the button of the panel in its corner") {
  const TrackpadPageLayout layout(OVER_THE_KEYBOARD, false);
  CHECK(layout.trackpadFrame() == PageRect(12, 71, 416, 575));
  CHECK(layout.panelButtonFrame() == PageRect(376, 594, 44, 44));
}
