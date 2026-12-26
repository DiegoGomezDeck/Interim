#include "panels/AltoCardLayout.hpp"

#include "doctest.h"


static const PageSize AVAILABLE(290, 600);

TEST_CASE("AltoCardLayout makes the card as tall as its header, its info, its Screenshot button and the row of its commands need, within the room there is") {
  CHECK(AltoCardLayout::sizeFor(AVAILABLE, 200, true, false).height() == 44 + 200 + 46 + 44 + 14);
  CHECK(AltoCardLayout::sizeFor(AVAILABLE, 200, false, false).height() == 290);
  CHECK(AltoCardLayout::sizeFor(AVAILABLE, 2000, true, false).height() == AVAILABLE.height());
}

TEST_CASE("AltoCardLayout puts the button that closes the card and the name at its top, the button at the left, then the info and the Screenshot button, and at its bottom the list of commands with the button that types the chosen one at its right, as high as it") {
  const AltoCardLayout layout(PageSize(290, 348), true, false, false);
  CHECK(layout.nameFrame() == PageRect(44, 0, 232, 44));
  CHECK(layout.closeFrame() == PageRect(0, 0, 44, 44));
  CHECK(layout.infoFrame() == PageRect(0, 44, 290, 200));
  CHECK(layout.screenshotFrame() == PageRect(14, 244, 262, 32));
  CHECK(layout.commandListFrame() == PageRect(14, 290, 212, 44));
  CHECK(layout.typeFrame() == PageRect(232, 290, 44, 44));
}

TEST_CASE("AltoCardLayout of an Alto with no commands leaves the card to its info and its Screenshot button") {
  const AltoCardLayout layout(PageSize(290, 400), false, false, false);
  CHECK(layout.infoFrame() == PageRect(0, 44, 290, 310));
  CHECK(layout.screenshotFrame() == PageRect(14, 354, 262, 32));
}

TEST_CASE("AltoCardLayout puts the power button at the right, the name, which gives it its room, between it and the button that closes the card") {
  const AltoCardLayout layout(PageSize(290, 302), true, true, false);
  CHECK(layout.nameFrame() == PageRect(44, 0, 142, 44));
  CHECK(layout.powerFrame() == PageRect(192, 6, 84, 32));
  CHECK(layout.closeFrame() == PageRect(0, 0, 44, 44));
}

TEST_CASE("AltoCardLayout gives the printed sheets of an Alto with a printer a strip of 200 points between its info and its Screenshot button") {
  const AltoCardLayout layout(PageSize(290, 562), true, false, true);
  CHECK(AltoCardLayout::sizeFor(AVAILABLE, 200, true, true).height() == 562);
  CHECK(layout.infoFrame() == PageRect(0, 44, 290, 200));
  CHECK(layout.printerFrame() == PageRect(14, 244, 262, 200));
  CHECK(layout.screenshotFrame() == PageRect(14, 458, 262, 32));
  CHECK(layout.commandListFrame() == PageRect(14, 504, 212, 44));
}

TEST_CASE("AltoCardLayout puts the printed sheets of an Alto with no commands over its Screenshot button at the bottom of the card") {
  const AltoCardLayout layout(PageSize(290, 504), false, false, true);
  CHECK(AltoCardLayout::sizeFor(AVAILABLE, 200, false, true).height() == 504);
  CHECK(layout.infoFrame() == PageRect(0, 44, 290, 200));
  CHECK(layout.printerFrame() == PageRect(14, 244, 262, 200));
}
