#include "panels/AltoCardLayout.hpp"

#include "doctest.h"


static const PageSize AVAILABLE(290, 600);

TEST_CASE("AltoCardLayout makes the card as tall as its header, its info and the row of its commands need, within the room there is") {
  CHECK(AltoCardLayout::sizeFor(AVAILABLE, 200, true, false).height() == 44 + 200 + 44 + 14);
  CHECK(AltoCardLayout::sizeFor(AVAILABLE, 200, false, false).height() == 244);
  CHECK(AltoCardLayout::sizeFor(AVAILABLE, 2000, true, false).height() == AVAILABLE.height());
}

TEST_CASE("AltoCardLayout puts the name and the button that closes the card at its top, then the info, and at its bottom the list of commands with the button that types the chosen one at its right, as high as it") {
  const AltoCardLayout layout(PageSize(290, 302), true, false, false);
  CHECK(layout.nameFrame() == PageRect(14, 0, 232, 44));
  CHECK(layout.closeFrame() == PageRect(246, 0, 44, 44));
  CHECK(layout.infoFrame() == PageRect(0, 44, 290, 200));
  CHECK(layout.commandListFrame() == PageRect(14, 244, 212, 44));
  CHECK(layout.typeFrame() == PageRect(232, 244, 44, 44));
}

TEST_CASE("AltoCardLayout of an Alto with no commands leaves the card to its info") {
  const AltoCardLayout layout(PageSize(290, 400), false, false, false);
  CHECK(layout.infoFrame() == PageRect(0, 44, 290, 356));
}

TEST_CASE("AltoCardLayout puts the power button between the name, which gives it its room, and the button that closes the card") {
  const AltoCardLayout layout(PageSize(290, 302), true, true, false);
  CHECK(layout.nameFrame() == PageRect(14, 0, 142, 44));
  CHECK(layout.powerFrame() == PageRect(162, 6, 84, 32));
  CHECK(layout.closeFrame() == PageRect(246, 0, 44, 44));
}

TEST_CASE("AltoCardLayout gives the printed sheets of an Alto with a printer a strip of 200 points between its info and its commands") {
  const AltoCardLayout layout(PageSize(290, 516), true, false, true);
  CHECK(AltoCardLayout::sizeFor(AVAILABLE, 200, true, true).height() == 516);
  CHECK(layout.infoFrame() == PageRect(0, 44, 290, 200));
  CHECK(layout.printerFrame() == PageRect(14, 244, 262, 200));
  CHECK(layout.commandListFrame() == PageRect(14, 458, 212, 44));
}

TEST_CASE("AltoCardLayout puts the printed sheets of an Alto with no commands at the bottom of the card") {
  const AltoCardLayout layout(PageSize(290, 458), false, false, true);
  CHECK(AltoCardLayout::sizeFor(AVAILABLE, 200, false, true).height() == 458);
  CHECK(layout.infoFrame() == PageRect(0, 44, 290, 200));
  CHECK(layout.printerFrame() == PageRect(14, 244, 262, 200));
}
