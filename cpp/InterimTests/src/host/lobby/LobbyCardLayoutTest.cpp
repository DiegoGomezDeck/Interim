#include "../panels/GeometryPrinting.hpp"
#include "lobby/LobbyCardLayout.hpp"

#include "doctest.h"


static const LobbyCardShape LARGE = LobbyCardShape::large(330, 160);
static const LobbyCardShape SMALL = LobbyCardShape::small(184, 130);

TEST_CASE("LobbyCardShape gives a card the proportion of the Alto screen, 606 by 808") {
  CHECK(LARGE.width() == 330);
  CHECK(LARGE.height() == 440);
  CHECK(LobbyCardShape::large(383, 160).height() == 511);
}

TEST_CASE("LobbyCardShape gives the whole of a card to its screenshot, with a panel for its body over the bottom") {
  CHECK(LARGE.thumbnailFrame() == PageRect(0, 0, 330, 440));
  CHECK(LARGE.panelFrame() == PageRect(0, 280, 330, 160));
  CHECK(LARGE.uncoveredThumbnailFrame() == PageRect(0, 0, 330, 280));
  CHECK(LARGE.bodyWidth() == 298);
}

TEST_CASE("LobbyCardShape makes a card taller rather than leave less than a third of its width over the panel") {
  const LobbyCardShape shape = LobbyCardShape::large(330, 400);
  CHECK(shape.uncoveredThumbnailFrame() == PageRect(0, 0, 330, 110));
  CHECK(shape.height() == 510);
}

TEST_CASE("LobbyCardShape shows the whole width of a screenshot, so that every Alto of a room is seen") {
  CHECK(LARGE.thumbnailOf(PageSize(606, 808)).width() == 330);
  CHECK(LARGE.thumbnailOf(PageSize(606, 808)).height() == 440);
  CHECK(LARGE.thumbnailOf(PageSize(1212, 808)).width() == 330);
  CHECK(LARGE.thumbnailOf(PageSize(1212, 808)).height() == 220);
}

TEST_CASE("LobbyCardShape blurs what is under the panel by 0.5 % of the width of the card, so that small screens are still seen behind its texts") {
  CHECK(LobbyCardShape::large(400, 160).panelBlur() == doctest::Approx(2));
}

TEST_CASE("LobbyCardShape gives a small card the look of a large one, with less space around its texts and without the description") {
  CHECK(SMALL.thumbnailFrame() == PageRect(0, 0, 184, 245));
  CHECK(SMALL.panelFrame() == PageRect(0, 115, 184, 130));
  CHECK(SMALL.bodyWidth() == 184 - 2 * 11);
  CHECK_FALSE(SMALL.showsDescription());
  CHECK(LARGE.showsDescription());
}

TEST_CASE("LobbyCardLayout places the texts of a card one under the other and its traits at the bottom, however tall its row makes it") {
  const LobbyCardLayout layout(LARGE, {40, 38}, 50);
  CHECK(layout.bodyHeight() == 14 + 40 + 6 + 38 + 6 + 8 + 50 + 16);
  CHECK(layout.textFrame(0) == PageRect(16, 294, 298, 40));
  CHECK(layout.textFrame(1) == PageRect(16, 340, 298, 38));
  CHECK(layout.traitsFrame() == PageRect(16, 374, 298, 50));
}

TEST_CASE("LobbyCardLayout leaves no room for a text that is not there") {
  const LobbyCardLayout layout(LARGE, {20, 0, 16}, 24);
  CHECK(layout.bodyHeight() == 14 + 20 + 6 + 16 + 6 + 8 + 24 + 16);
  CHECK(layout.textFrame(2) == PageRect(16, 320, 298, 16));
}

TEST_CASE("LobbyCardLayout places the texts of a small card closer to its edges") {
  const LobbyCardLayout layout(SMALL, {40}, 24);
  CHECK(layout.bodyHeight() == 9 + 40 + 6 + 8 + 24 + 11);
  CHECK(layout.textFrame(0) == PageRect(11, 124, 162, 40));
  CHECK(layout.traitsFrame() == PageRect(11, 210, 162, 24));
}
