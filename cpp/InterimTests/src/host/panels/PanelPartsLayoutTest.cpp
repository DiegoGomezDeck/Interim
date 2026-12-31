#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/PanelPartsLayout.hpp"


static const PageRect  AREA(0, 130, 391, 1056);
static const PageRect  SHORT_AREA(0, 130, 325, 252);
static const PanelPart FOLDED = PanelPart::folded();

TEST_CASE("PanelPartsLayout puts Appearance first, as tall as its choices, gives Info the height of its text, Help the rest, and leaves Using Interim folded at the bottom, eight points between them") {
  const PanelPartsLayout layout(AREA, PanelPart::open(300), PanelPart::open(100), PanelPart::open(700), FOLDED);
  CHECK(layout.appearanceFrame() == PageRect(0, 130, 391, 344));
  CHECK(layout.infoFrame() == PageRect(0, 482, 391, 144));
  CHECK(layout.helpFrame() == PageRect(0, 634, 391, 500));
  CHECK(layout.usingInterimFrame() == PageRect(0, 1142, 391, 44));
  CHECK(layout.bottom() == AREA.maxY());
  CHECK_FALSE(layout.isLongerThanItsArea());
}

TEST_CASE("PanelPartsLayout gives a long Info at most two fifths of the area while a help is open") {
  const PanelPartsLayout layout(AREA, FOLDED, PanelPart::open(900), PanelPart::open(700), FOLDED);
  CHECK(layout.infoFrame().height() == doctest::Approx(422.4));
  CHECK(layout.bottom() == doctest::Approx(AREA.maxY()));
}

TEST_CASE("PanelPartsLayout gives Using Interim the room of Help") {
  const PanelPartsLayout layout(AREA, FOLDED, PanelPart::open(100), FOLDED, PanelPart::open(700));
  CHECK(layout.appearanceFrame() == PageRect(0, 130, 391, 44));
  CHECK(layout.helpFrame() == PageRect(0, 334, 391, 44));
  CHECK(layout.usingInterimFrame() == PageRect(0, 386, 391, 800));
}

TEST_CASE("PanelPartsLayout gives the help the room of a folded Appearance") {
  const PanelPartsLayout layout(AREA, FOLDED, FOLDED, PanelPart::open(700), FOLDED);
  CHECK(layout.appearanceFrame() == PageRect(0, 130, 391, 44));
  CHECK(layout.helpFrame() == PageRect(0, 234, 391, 900));
}

TEST_CASE("PanelPartsLayout with no help open stacks its parts from the top, each as tall as what it shows") {
  const PanelPartsLayout layout(AREA, FOLDED, PanelPart::open(100), FOLDED, FOLDED);
  CHECK(layout.infoFrame() == PageRect(0, 182, 391, 144));
  CHECK(layout.usingInterimFrame() == PageRect(0, 386, 391, 44));
  CHECK(layout.bottom() == 430);
}

TEST_CASE("PanelPartsLayout of an iPhone in landscape gives every part its whole height, longer than its area, for the panel to scroll") {
  const PanelPartsLayout layout(SHORT_AREA, FOLDED, PanelPart::open(300), PanelPart::open(700), FOLDED);
  CHECK(layout.infoFrame().height() == 344);
  CHECK(layout.helpFrame() == PageRect(0, 534, 325, 744));
  CHECK(layout.isLongerThanItsArea());
}

TEST_CASE("PanelPartsLayout gives a help whose height is not known yet two hundred points where little is left") {
  const PanelPartsLayout layout(SHORT_AREA, FOLDED, PanelPart::open(300), PanelPart::open(0), FOLDED);
  CHECK(layout.helpFrame().height() == 244);
}
