#include "panels/AltoCardLayout.hpp"

#include "doctest.h"


static const PageSize AVAILABLE(290, 600);

TEST_CASE("AltoCardLayout makes the card as tall as its header, its info and its commands need, within the room there is") {
  CHECK(AltoCardLayout::sizeFor(AVAILABLE, 200, 2).height() == 44 + 200 + 2 * 44 + 6 + 14);
  CHECK(AltoCardLayout::sizeFor(AVAILABLE, 200, 0).height() == 244);
  CHECK(AltoCardLayout::sizeFor(AVAILABLE, 2000, 2).height() == AVAILABLE.height());
}

TEST_CASE("AltoCardLayout puts the name and the button that closes the card at its top, then the info and the commands at its bottom") {
  const AltoCardLayout layout(PageSize(290, 352), 2);
  CHECK(layout.nameFrame() == PageRect(14, 0, 232, 44));
  CHECK(layout.closeFrame() == PageRect(246, 0, 44, 44));
  CHECK(layout.infoFrame() == PageRect(0, 44, 290, 200));
  CHECK(layout.commandsFrame() == PageRect(0, 244, 290, 108));
  CHECK(layout.commandFrame(0) == PageRect(14, 0, 262, 44));
  CHECK(layout.commandFrame(1) == PageRect(14, 50, 262, 44));
}

TEST_CASE("AltoCardLayout gives many commands half of the card, to scroll in, and leaves the rest to the info") {
  const AltoCardLayout layout(PageSize(290, 400), 10);
  CHECK(layout.commandsFrame() == PageRect(0, 200, 290, 200));
  CHECK(layout.commandsSize().height() == 508);
  CHECK(layout.infoFrame() == PageRect(0, 44, 290, 156));
}

TEST_CASE("AltoCardLayout of an Alto with no commands leaves the card to its info") {
  const AltoCardLayout layout(PageSize(290, 400), 0);
  CHECK(layout.commandsFrame().height() == 0);
  CHECK(layout.infoFrame() == PageRect(0, 44, 290, 356));
}
