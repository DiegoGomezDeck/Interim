#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/PageSize.hpp"
#include "panels/RightPanelLayout.hpp"


static const PageSize PANEL(399, 1194);
static const int      FIVE_TILES           = 5;
static const int      ONE_ALTO             = 6;
static const int      WITH_A_STORY         = 7;
static const int      SEVERAL_WITH_A_STORY = 8;
static const double   NO_BUTTON            = 0;
static const double   BUTTON_REACH         = 56;
static const PageSize IPHONE(333, 852);
static const PageSize LOW(400, 419);

TEST_CASE("RightPanelLayout heads the panel with the button that closes it, at the left, and the name of the room") {
  const RightPanelLayout layout(PANEL, FIVE_TILES, NO_BUTTON);
  CHECK(layout.closeFrame() == PageRect(0, 6, 44, 44));
  CHECK(layout.nameFrame() == PageRect(48, 6, 343, 44));
}

TEST_CASE("RightPanelLayout paints its header as wide as the panel, its grip included") {
  CHECK(RightPanelLayout(PANEL, FIVE_TILES, NO_BUTTON).headerFrame() == PageRect(-18, 0, 417, 122));
}

TEST_CASE("RightPanelLayout shares the row under the name between up to five tiles") {
  const RightPanelLayout three(PANEL, 3, NO_BUTTON);
  CHECK(three.tileFrame(0) == PageRect(0, 56, 379.0 / 3, 56));
  CHECK(three.tileFrame(2).maxX() == doctest::Approx(391));
  const RightPanelLayout five(PANEL, FIVE_TILES, NO_BUTTON);
  CHECK(five.tileFrame(0) == PageRect(0, 56, 73.4, 56));
  CHECK(five.tileFrame(4).maxX() == doctest::Approx(391));
}

TEST_CASE("RightPanelLayout puts more than five tiles in two rows, each as wide as the panel, the first one with the odd tile") {
  const RightPanelLayout six(PANEL, ONE_ALTO, NO_BUTTON);
  CHECK(six.tileFrame(2).maxX() == doctest::Approx(391));
  CHECK(six.tileFrame(3) == PageRect(0, 118, 379.0 / 3, 56));
  const RightPanelLayout seven(PANEL, WITH_A_STORY, NO_BUTTON);
  CHECK(seven.tileFrame(3).maxX() == doctest::Approx(391));
  CHECK(seven.tileFrame(4) == PageRect(0, 118, 379.0 / 3, 56));
  CHECK(seven.headerFrame() == PageRect(-18, 0, 417, 184));
  const RightPanelLayout eight(PANEL, SEVERAL_WITH_A_STORY, NO_BUTTON);
  CHECK(eight.tileFrame(3).maxX() == doctest::Approx(391));
  CHECK(eight.tileFrame(7).maxX() == doctest::Approx(391));
  CHECK(eight.headerFrame() == seven.headerFrame());
}

TEST_CASE("RightPanelLayout gives each tile of an iPhone more than a finger") {
  CHECK(RightPanelLayout(IPHONE, FIVE_TILES, NO_BUTTON).tileFrame(4).width() > 44);
  CHECK(RightPanelLayout(IPHONE, SEVERAL_WITH_A_STORY, NO_BUTTON).tileFrame(0).width() > 44);
}

TEST_CASE("RightPanelLayout leaves to the parts the rest of the panel, within its margins") {
  const RightPanelLayout layout(PANEL, FIVE_TILES, NO_BUTTON);
  CHECK(layout.scrollFrame() == PageRect(0, 122, 399, 1072));
  CHECK(layout.partsArea() == PageRect(0, 8, 391, 1056));
}

TEST_CASE("RightPanelLayout has lower tiles in a low panel, as an iPhone's in landscape, to leave its height to the parts") {
  const RightPanelLayout low(LOW, WITH_A_STORY, NO_BUTTON);
  CHECK(low.tileFrame(0).height() == 44);
  CHECK(low.headerFrame().height() == 160);
  CHECK(low.scrollFrame() == PageRect(0, 160, 400, 259));
}

TEST_CASE("RightPanelLayout ends the parts over the round button, for the last one to rise over it") {
  const RightPanelLayout layout(PANEL, FIVE_TILES, BUTTON_REACH);
  CHECK(layout.scrollFrame() == PageRect(0, 122, 399, 1072));
  CHECK(layout.partsArea() == PageRect(0, 8, 391, 1000));
}

TEST_CASE("RightPanelLayout has a place for the round button under its header, but not in a panel so low that the button would cover the tiles") {
  CHECK(RightPanelLayout(LOW, WITH_A_STORY, BUTTON_REACH).hasPlaceForTheButton());
  CHECK(RightPanelLayout(PageSize(400, 216), WITH_A_STORY, BUTTON_REACH).hasPlaceForTheButton());
  const RightPanelLayout overTheKeyboard(PageSize(400, 154), WITH_A_STORY, BUTTON_REACH);
  CHECK_FALSE(overTheKeyboard.hasPlaceForTheButton());
  CHECK(overTheKeyboard.partsArea().height() == RightPanelLayout(PageSize(400, 154), WITH_A_STORY, NO_BUTTON).partsArea().height());
}
