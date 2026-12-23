#include "../panels/GeometryPrinting.hpp"
#include "lobby/LobbyCardLayout.hpp"

#include "doctest.h"


static const LobbyCardShape UPRIGHT = LobbyCardShape::upright(320);
static const LobbyCardShape LYING   = LobbyCardShape::lying(378);

TEST_CASE("LobbyCardShape puts the screenshot of an upright card over its texts, as wide as the card and 4 by 3") {
  CHECK(UPRIGHT.thumbnailFrame() == PageRect(0, 0, 320, 240));
  CHECK(UPRIGHT.bodyWidth() == 288);
}

TEST_CASE("LobbyCardShape puts the screenshot of a lying card at the left of its texts, 72 by 96") {
  CHECK(LYING.thumbnailFrame() == PageRect(0, 0, 72, 96));
  CHECK(LYING.bodyWidth() == 378 - 72 - 24);
}

TEST_CASE("LobbyCardLayout places the texts of a card one under the other and its traits at the bottom, however tall its row makes it") {
  const LobbyCardLayout layout(UPRIGHT, {40, 38}, 50);
  CHECK(layout.height() == 240 + 14 + 40 + 6 + 38 + 6 + 8 + 50 + 16);
  CHECK(layout.textFrame(0) == PageRect(16, 254, 288, 40));
  CHECK(layout.textFrame(1) == PageRect(16, 300, 288, 38));
  CHECK(layout.traitsFrame(500) == PageRect(16, 434, 288, 50));
}

TEST_CASE("LobbyCardLayout leaves no room for a text that is not there") {
  const LobbyCardLayout layout(UPRIGHT, {20, 0, 16}, 24);
  CHECK(layout.height() == 240 + 14 + 20 + 6 + 16 + 6 + 8 + 24 + 16);
  CHECK(layout.textFrame(2) == PageRect(16, 280, 288, 16));
}

TEST_CASE("LobbyCardLayout makes a lying card at least as tall as its screenshot") {
  CHECK(LobbyCardLayout(LYING, {20}, 24).height() == 96);
  CHECK(LobbyCardLayout(LYING, {40, 38}, 50).height() == 10 + 40 + 6 + 38 + 6 + 8 + 50 + 10);
  CHECK(LobbyCardLayout(LYING, {40, 38}, 50).textFrame(0) == PageRect(84, 10, 282, 40));
}
