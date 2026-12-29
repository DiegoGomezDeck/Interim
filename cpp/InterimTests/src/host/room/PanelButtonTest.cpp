#include "doctest.h"

#include "host/panels/GeometryPrinting.hpp"
#include "room/PanelButton.hpp"


static const PanelButton BUTTON(PageRect(20, 100, 800, 1000));

TEST_CASE("PanelButton is a finger wide at the bottom right of its page, 12 points inside, clear of the round corner of an iPhone") {
  CHECK(BUTTON.frame() == PageRect(764, 1044, 44, 44));
}

TEST_CASE("PanelButton leaves free the page above it, or the one at its left") {
  CHECK(BUTTON.pageAbove() == PageRect(20, 100, 800, 944));
  CHECK(BUTTON.pageBeside() == PageRect(20, 100, 744, 1000));
}
