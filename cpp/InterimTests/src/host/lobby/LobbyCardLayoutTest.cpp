#include "../panels/GeometryPrinting.hpp"
#include "lobby/LobbyCardLayout.hpp"

#include "doctest.h"


static const LobbyCardShape UPRIGHT = LobbyCardShape::upright(330, 160);
static const LobbyCardShape LYING   = LobbyCardShape::lying(378, 168);

TEST_CASE("LobbyCardShape gives an upright card the proportion of the Alto screen, 606 by 808") {
  CHECK(UPRIGHT.width() == 330);
  CHECK(UPRIGHT.height() == 440);
  CHECK(LobbyCardShape::upright(383, 160).height() == 511);
}

TEST_CASE("LobbyCardShape gives the screenshot of an upright card the width of the card and the height its body leaves") {
  CHECK(UPRIGHT.thumbnailFrame() == PageRect(0, 0, 330, 280));
  CHECK(LobbyCardShape::upright(330, 200).thumbnailFrame() == PageRect(0, 0, 330, 240));
  CHECK(UPRIGHT.bodyWidth() == 298);
}

TEST_CASE("LobbyCardShape makes an upright card taller rather than its screenshot lower than a third of its width") {
  const LobbyCardShape shape = LobbyCardShape::upright(330, 400);
  CHECK(shape.thumbnailFrame() == PageRect(0, 0, 330, 110));
  CHECK(shape.height() == 510);
}

TEST_CASE("LobbyCardShape puts the screenshot of a lying card at the left of its texts, 72 by 96") {
  CHECK(LYING.thumbnailFrame() == PageRect(0, 0, 72, 96));
  CHECK(LYING.bodyWidth() == 378 - 72 - 24);
}

TEST_CASE("LobbyCardShape makes a lying card as tall as its body, and at least as its screenshot") {
  CHECK(LYING.height() == 168);
  CHECK(LobbyCardShape::lying(378, 64).height() == 96);
}

TEST_CASE("LobbyCardLayout places the texts of a card one under the other and its traits at the bottom, however tall its row makes it") {
  const LobbyCardLayout layout(UPRIGHT, {40, 38}, 50);
  CHECK(layout.bodyHeight() == 14 + 40 + 6 + 38 + 6 + 8 + 50 + 16);
  CHECK(layout.textFrame(0) == PageRect(16, 294, 298, 40));
  CHECK(layout.textFrame(1) == PageRect(16, 340, 298, 38));
  CHECK(layout.traitsFrame() == PageRect(16, 374, 298, 50));
}

TEST_CASE("LobbyCardLayout leaves no room for a text that is not there") {
  const LobbyCardLayout layout(UPRIGHT, {20, 0, 16}, 24);
  CHECK(layout.bodyHeight() == 14 + 20 + 6 + 16 + 6 + 8 + 24 + 16);
  CHECK(layout.textFrame(2) == PageRect(16, 320, 298, 16));
}

TEST_CASE("LobbyCardLayout places the texts of a lying card beside its screenshot") {
  const LobbyCardLayout layout(LYING, {40, 38}, 50);
  CHECK(layout.bodyHeight() == 10 + 40 + 6 + 38 + 6 + 8 + 50 + 10);
  CHECK(layout.textFrame(0) == PageRect(84, 10, 282, 40));
  CHECK(layout.traitsFrame() == PageRect(84, 108, 282, 50));
}
