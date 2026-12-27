#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/AltoCardLayout.hpp"


static const double WIDTH        = 393;
static const double ONE_LINE     = 17;
static const double THREE_LINES  = 51;
static const int    WITH_POWER   = 2;
static const int    WITHOUT_IT   = 1;

TEST_CASE("AltoCardLayout heads the card with the button that closes it, the name of its Alto and its status under the name") {
  const AltoCardLayout layout(WIDTH, ONE_LINE, WITH_POWER);
  CHECK(layout.closeFrame() == PageRect(8, 6, 44, 44));
  CHECK(layout.nameFrame() == PageRect(56, 8.5, 329, 22));
  CHECK(layout.statusFrame() == PageRect(56, 30.5, 329, 17));
  CHECK(layout.headerFrame() == PageRect(0, 0, 393, 122));
}

TEST_CASE("AltoCardLayout grows its header for a status of several lines, as where an Alto halted") {
  const AltoCardLayout layout(WIDTH, THREE_LINES, WITH_POWER);
  CHECK(layout.nameFrame() == PageRect(56, 6, 329, 22));
  CHECK(layout.statusFrame() == PageRect(56, 28, 329, 51));
  CHECK(layout.tileFrame(0).minY() == 85);
  CHECK(layout.headerFrame().height() == 151);
}

TEST_CASE("AltoCardLayout puts Screenshot and Power off side by side, and Screenshot alone on an Alto with no power button") {
  CHECK(AltoCardLayout(WIDTH, ONE_LINE, WITH_POWER).tileFrame(0) == PageRect(8, 56, 185.5, 56));
  CHECK(AltoCardLayout(WIDTH, ONE_LINE, WITH_POWER).tileFrame(1) == PageRect(199.5, 56, 185.5, 56));
  CHECK(AltoCardLayout(WIDTH, ONE_LINE, WITHOUT_IT).tileFrame(0) == PageRect(8, 56, 377, 56));
}

TEST_CASE("AltoCardLayout is as tall as its header and its parts, within the room there is, where its parts scroll") {
  const AltoCardLayout layout(WIDTH, ONE_LINE, WITH_POWER);
  CHECK(layout.heightWith(300, 1000) == 438);
  CHECK(layout.heightWith(3000, 1000) == 1000);
  CHECK(layout.partsFrame(1000) == PageRect(8, 130, 377, 862));
  CHECK(layout.partsFrame(100).height() == 0);
}

TEST_CASE("AltoCardLayout is 393 points wide where the page has room for it, and four points from each edge of a narrower one") {
  CHECK(AltoCardLayout::widthIn(834) == 393);
  CHECK(AltoCardLayout::widthIn(390) == 382);
}
