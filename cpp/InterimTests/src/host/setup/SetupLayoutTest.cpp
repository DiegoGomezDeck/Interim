#include "doctest.h"

#include "../panels/GeometryPrinting.hpp"
#include "panels/PageSize.hpp"
#include "setup/SetupLayout.hpp"


static const PageSize PANEL(399, 1194);
static const PageSize LOW(333, 390);
static const double   NO_BANNER = 0;

TEST_CASE("SetupLayout heads Setup with Back beside its name, the room and the start, and its ground goes on under the grip") {
  const SetupLayout layout(PANEL, true, true, NO_BANNER, 301);
  CHECK(layout.headerFrame() == PageRect(-18, 0, 417, 70));
  CHECK(layout.backFrame() == PageRect(0, 13, 92, 44));
  CHECK(layout.titleFrame() == PageRect(102, 8, 289, 22));
  CHECK(layout.roomFrame() == PageRect(102, 30, 289, 16));
  CHECK(layout.startFrame() == PageRect(102, 46, 289, 16));
}

TEST_CASE("SetupLayout while the room runs has no Back nor start, and its name goes to the left") {
  const SetupLayout layout(PANEL, false, false, NO_BANNER, 301);
  CHECK(layout.headerFrame() == PageRect(-18, 0, 417, 60));
  CHECK(layout.titleFrame() == PageRect(8, 11, 383, 22));
  CHECK(layout.startFrame().height() == 0);
}

TEST_CASE("SetupLayout keeps the switch and START at the foot, in sight, and the rest between them and the header") {
  const SetupLayout layout(PANEL, true, true, NO_BANNER, 301);
  CHECK(layout.footFrame() == PageRect(-18, 1076, 417, 118));
  CHECK(layout.skipFrame() == PageRect(14, 1078, 363, 52));
  CHECK(layout.goFrame() == PageRect(0, 1132, 391, 52));
  CHECK(layout.scrollFrame() == PageRect(0, 70, 399, 1006));
}

TEST_CASE("SetupLayout puts the settings in a box under its title") {
  const SetupLayout layout(PANEL, true, true, NO_BANNER, 301);
  CHECK(layout.bannerFrame().height() == 0);
  CHECK(layout.boxFrame() == PageRect(0, 8, 391, 334));
  CHECK(layout.boxTitleFrame() == PageRect(0, 0, 391, 33));
  CHECK(layout.settingsFrame() == PageRect(0, 33, 391, 301));
  CHECK(layout.contentHeight() == 350);
}

TEST_CASE("SetupLayout puts what the snapshot proposes over the box, with the button that takes it under its text") {
  const SetupLayout layout(PANEL, true, true, 38, 301);
  CHECK(layout.bannerFrame() == PageRect(0, 8, 391, 110));
  CHECK(layout.bannerTextFrame() == PageRect(14, 10, 363, 38));
  CHECK(layout.takeFrame() == PageRect(14, 56, 363, 44));
  CHECK(layout.boxFrame().minY() == 126);
}

TEST_CASE("SetupLayout has a lower START in a low panel, as an iPhone's in landscape") {
  const SetupLayout layout(LOW, true, true, NO_BANNER, 301);
  CHECK(layout.goFrame().height() == 44);
  CHECK(layout.scrollFrame().maxY() == layout.footFrame().minY());
  CHECK(layout.scrollFrame().height() > 200);
}
