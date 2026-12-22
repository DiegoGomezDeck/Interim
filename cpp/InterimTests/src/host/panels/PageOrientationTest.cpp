#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/EdgePanels.hpp"
#include "panels/PageOrientation.hpp"
#include "screen/AntialiasedScaling.hpp"


static const PageRect IPAD_11_TALL(0, 0, 834, 1194);
static const PageRect IPAD_11_WIDE(0, 0, 1194, 834);
static const double   RIGHT_PANEL      = 360;
static const double   KEYBOARD_PANEL   = 280;
static const double   KEYSET_PANEL     = 300;
static const double   ALTO_WIDTH       = 606;
static const double   ALTO_HEIGHT      = 808;
static const double   PIXELS_PER_POINT = 2;

static EdgePanels iPadPanels() {
  EdgePanels panels;
  panels.addOverlay(Edge::RIGHT, RIGHT_PANEL);
  panels.add(Edge::BOTTOM, KEYBOARD_PANEL);
  panels.add(Edge::LEFT, KEYSET_PANEL);
  return panels;
}

static EdgePanels arrangedFor(const PageRect& page) {
  EdgePanels panels = iPadPanels();
  PageOrientation::of(page.size()).arrange(&panels);
  return panels;
}

TEST_CASE("PageOrientation leaves the right panel laid over the screen, closed, on a page taller than wide") {
  const EdgePanels panels = arrangedFor(IPAD_11_TALL);
  CHECK_FALSE(panels.isOpen(Edge::RIGHT));
  CHECK(panels.isOverlay(Edge::RIGHT));
  CHECK(panels.freeIn(IPAD_11_TALL) == IPAD_11_TALL);
}

TEST_CASE("PageOrientation takes a square page as taller than wide") {
  const PageRect square(0, 0, 1000, 1000);
  CHECK_FALSE(arrangedFor(square).isPinned(Edge::RIGHT));
}

TEST_CASE("PageOrientation pins the right panel beside the screen on a page wider than tall, leaving the screen the page left of it") {
  const EdgePanels panels = arrangedFor(IPAD_11_WIDE);
  CHECK(panels.isPinned(Edge::RIGHT));
  CHECK(panels.frameIn(Edge::RIGHT, IPAD_11_WIDE) == PageRect(834, 0, 360, 834));
  CHECK(panels.freeIn(IPAD_11_WIDE) == PageRect(0, 0, 834, 834));
}

TEST_CASE("PageOrientation leaves the antialiased screen of an 11-inch iPad in landscape left of the right panel, centred at two pixels for each Alto point, as the page's height is less than a tenth above them") {
  const PageRect screen = AntialiasedScaling().screenIn(IPAD_11_WIDE, arrangedFor(IPAD_11_WIDE).freeIn(IPAD_11_WIDE), PageSize(ALTO_WIDTH, ALTO_HEIGHT), PIXELS_PER_POINT);
  CHECK(screen.minX() == 114);
  CHECK(screen.minY() == 13);
  CHECK(screen.width() == doctest::Approx(ALTO_WIDTH));
  CHECK(screen.height() == doctest::Approx(ALTO_HEIGHT));
  CHECK(screen.maxX() <= 834);
}

TEST_CASE("PageOrientation leaves the keyboard and the keyset sliding in on a page wider than tall, the right panel above the keyboard") {
  EdgePanels panels = arrangedFor(IPAD_11_WIDE);
  panels.open(Edge::BOTTOM);
  panels.open(Edge::LEFT);
  CHECK(panels.frameIn(Edge::BOTTOM, IPAD_11_WIDE) == PageRect(0, 554, 1194, 280));
  CHECK(panels.frameIn(Edge::RIGHT, IPAD_11_WIDE) == PageRect(834, 0, 360, 554));
  CHECK(panels.freeIn(IPAD_11_WIDE) == PageRect(300, 0, 534, 554));
}

TEST_CASE("PageOrientation gives the right panel back laid over the screen, as it was, when the page turns taller than wide again") {
  EdgePanels panels = iPadPanels();
  PageOrientation::of(IPAD_11_WIDE.size()).arrange(&panels);
  PageOrientation::of(IPAD_11_TALL.size()).arrange(&panels);
  CHECK_FALSE(panels.isPinned(Edge::RIGHT));
  CHECK_FALSE(panels.isOpen(Edge::RIGHT));
  CHECK(panels.isOverlay(Edge::RIGHT));
  CHECK(panels.freeIn(IPAD_11_TALL) == IPAD_11_TALL);
}
