#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/PanelPartsLayout.hpp"


static const PageRect AREA(8, 60, 300, 700);

TEST_CASE("PanelPartsLayout puts the title of Info at the top, Info under it with two fifths of the area, and Help with its title in the rest") {
  const PanelPartsLayout layout(AREA, true, true);
  CHECK(layout.infoTitleFrame() == PageRect(8, 60, 300, 44));
  CHECK(layout.infoFrame() == PageRect(8, 104, 300, 236));
  CHECK(layout.helpTitleFrame() == PageRect(8, 340, 300, 44));
  CHECK(layout.helpFrame() == PageRect(8, 384, 300, 376));
}

TEST_CASE("PanelPartsLayout gives Help all but the titles when Info is folded") {
  const PanelPartsLayout layout(AREA, false, true);
  CHECK(layout.infoFrame() == PageRect(8, 104, 300, 0));
  CHECK(layout.helpTitleFrame() == PageRect(8, 104, 300, 44));
  CHECK(layout.helpFrame() == PageRect(8, 148, 300, 612));
}

TEST_CASE("PanelPartsLayout gives Info all but the titles when Help is folded") {
  const PanelPartsLayout layout(AREA, true, false);
  CHECK(layout.infoFrame() == PageRect(8, 104, 300, 612));
  CHECK(layout.helpTitleFrame() == PageRect(8, 716, 300, 44));
  CHECK(layout.helpFrame() == PageRect(8, 760, 300, 0));
}

TEST_CASE("PanelPartsLayout with both parts folded shows only their titles, one under the other") {
  const PanelPartsLayout layout(AREA, false, false);
  CHECK(layout.infoFrame() == PageRect(8, 104, 300, 0));
  CHECK(layout.helpTitleFrame() == PageRect(8, 104, 300, 44));
  CHECK(layout.helpFrame() == PageRect(8, 148, 300, 0));
}
