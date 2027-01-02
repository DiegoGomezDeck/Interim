#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/PanelPartsLayout.hpp"


static const PageRect  AREA(0, 130, 391, 1056);
static const PageRect  SHORT_AREA(0, 130, 325, 252);
static const PanelPart FOLDED = PanelPart::folded();

TEST_CASE("PanelPartsLayout gives the description the height of its text, Help the rest, and leaves Using Interim folded at the bottom, eight points between them") {
  const PanelPartsLayout layout(AREA, PanelPart::open(100), PanelPart::open(700), FOLDED);
  CHECK(layout.descriptionFrame() == PageRect(0, 130, 391, 144));
  CHECK(layout.helpFrame() == PageRect(0, 282, 391, 852));
  CHECK(layout.usingInterimFrame() == PageRect(0, 1142, 391, 44));
  CHECK(layout.bottom() == AREA.maxY());
  CHECK_FALSE(layout.isLongerThanItsArea());
}

TEST_CASE("PanelPartsLayout gives a long description at most two fifths of the area while a help is open") {
  const PanelPartsLayout layout(AREA, PanelPart::open(900), PanelPart::open(700), FOLDED);
  CHECK(layout.descriptionFrame().height() == doctest::Approx(422.4));
  CHECK(layout.bottom() == doctest::Approx(AREA.maxY()));
}

TEST_CASE("PanelPartsLayout gives Using Interim the room of Help") {
  const PanelPartsLayout layout(AREA, PanelPart::open(100), FOLDED, PanelPart::open(700));
  CHECK(layout.helpFrame() == PageRect(0, 282, 391, 44));
  CHECK(layout.usingInterimFrame() == PageRect(0, 334, 391, 852));
}

TEST_CASE("PanelPartsLayout gives the help the room of a folded description") {
  const PanelPartsLayout layout(AREA, FOLDED, PanelPart::open(700), FOLDED);
  CHECK(layout.helpFrame() == PageRect(0, 182, 391, 952));
}

TEST_CASE("PanelPartsLayout with no help open stacks its parts from the top, each as tall as what it shows") {
  const PanelPartsLayout layout(AREA, PanelPart::open(100), FOLDED, FOLDED);
  CHECK(layout.descriptionFrame() == PageRect(0, 130, 391, 144));
  CHECK(layout.usingInterimFrame() == PageRect(0, 334, 391, 44));
  CHECK(layout.bottom() == 378);
}

TEST_CASE("PanelPartsLayout of an iPhone in landscape gives every part its whole height, longer than its area, for the panel to scroll") {
  const PanelPartsLayout layout(SHORT_AREA, PanelPart::open(300), PanelPart::open(700), FOLDED);
  CHECK(layout.descriptionFrame().height() == 344);
  CHECK(layout.helpFrame() == PageRect(0, 482, 325, 744));
  CHECK(layout.isLongerThanItsArea());
}

TEST_CASE("PanelPartsLayout gives a help whose height is not known yet two hundred points where little is left") {
  const PanelPartsLayout layout(SHORT_AREA, PanelPart::open(300), PanelPart::open(0), FOLDED);
  CHECK(layout.helpFrame().height() == 244);
}
