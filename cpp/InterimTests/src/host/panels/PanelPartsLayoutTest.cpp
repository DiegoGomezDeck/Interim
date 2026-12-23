#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/PanelPartsLayout.hpp"


static const PageRect AREA(8, 60, 300, 700);

TEST_CASE("PanelPartsLayout puts the title of Info at the top, Info under it with two fifths of the area, Help with its title in the rest, and the title of Using Interim, folded, at the bottom") {
  const PanelPartsLayout layout(AREA, true, true, false);
  CHECK(layout.infoTitleFrame() == PageRect(8, 60, 300, 44));
  CHECK(layout.infoFrame() == PageRect(8, 104, 300, 236));
  CHECK(layout.helpTitleFrame() == PageRect(8, 340, 300, 44));
  CHECK(layout.helpFrame() == PageRect(8, 384, 300, 332));
  CHECK(layout.usingInterimTitleFrame() == PageRect(8, 716, 300, 44));
  CHECK(layout.usingInterimFrame() == PageRect(8, 760, 300, 0));
}

TEST_CASE("PanelPartsLayout gives Help all but the titles when the other parts are folded") {
  const PanelPartsLayout layout(AREA, false, true, false);
  CHECK(layout.infoFrame() == PageRect(8, 104, 300, 0));
  CHECK(layout.helpTitleFrame() == PageRect(8, 104, 300, 44));
  CHECK(layout.helpFrame() == PageRect(8, 148, 300, 568));
}

TEST_CASE("PanelPartsLayout gives Info all but the titles when the other parts are folded") {
  const PanelPartsLayout layout(AREA, true, false, false);
  CHECK(layout.infoFrame() == PageRect(8, 104, 300, 568));
  CHECK(layout.helpTitleFrame() == PageRect(8, 672, 300, 44));
  CHECK(layout.helpFrame() == PageRect(8, 716, 300, 0));
}

TEST_CASE("PanelPartsLayout gives Using Interim all but the titles when the other parts are folded") {
  const PanelPartsLayout layout(AREA, false, false, true);
  CHECK(layout.usingInterimTitleFrame() == PageRect(8, 148, 300, 44));
  CHECK(layout.usingInterimFrame() == PageRect(8, 192, 300, 568));
}

TEST_CASE("PanelPartsLayout shares what Info leaves between Help and Using Interim, half each, when all are open") {
  const PanelPartsLayout layout(AREA, true, true, true);
  CHECK(layout.infoFrame() == PageRect(8, 104, 300, 236));
  CHECK(layout.helpFrame() == PageRect(8, 384, 300, 166));
  CHECK(layout.usingInterimTitleFrame() == PageRect(8, 550, 300, 44));
  CHECK(layout.usingInterimFrame() == PageRect(8, 594, 300, 166));
}

TEST_CASE("PanelPartsLayout with every part folded shows only their titles, one under the other") {
  const PanelPartsLayout layout(AREA, false, false, false);
  CHECK(layout.infoFrame() == PageRect(8, 104, 300, 0));
  CHECK(layout.helpTitleFrame() == PageRect(8, 104, 300, 44));
  CHECK(layout.helpFrame() == PageRect(8, 148, 300, 0));
  CHECK(layout.usingInterimTitleFrame() == PageRect(8, 148, 300, 44));
}
