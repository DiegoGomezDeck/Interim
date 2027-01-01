#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/EdgePanels.hpp"


static const PageRect PAGE(0, 0, 800, 1000);
static const double   KEYBOARD = 300;
static const double   KEYSET   = 120;
static const double   BUTTONS  = 200;

static EdgePanels threePanels() {
  EdgePanels panels;
  panels.add(Edge::BOTTOM, KEYBOARD);
  panels.add(Edge::LEFT, KEYSET);
  panels.add(Edge::RIGHT, BUTTONS);
  return panels;
}

TEST_CASE("EdgePanels opens and closes the panels it has, all closed at first") {
  EdgePanels panels = threePanels();
  CHECK_FALSE(panels.isOpen(Edge::RIGHT));
  panels.open(Edge::RIGHT);
  CHECK(panels.isOpen(Edge::RIGHT));
  CHECK_FALSE(panels.isOpen(Edge::LEFT));
  panels.close(Edge::RIGHT);
  CHECK_FALSE(panels.isOpen(Edge::RIGHT));
}

TEST_CASE("EdgePanels holds an overlay beside the room, which then leaves it its page, or over it, until it lets it go") {
  EdgePanels panels;
  panels.addOverlay(Edge::RIGHT, BUTTONS);
  panels.open(Edge::RIGHT);
  CHECK_FALSE(panels.holdsAny());
  CHECK(panels.freeIn(PAGE) == PAGE);
  panels.hold(Edge::RIGHT, true);
  CHECK(panels.holdsAny());
  CHECK(panels.freeIn(PAGE) == PageRect(0, 0, 600, 1000));
  panels.hold(Edge::RIGHT, false);
  CHECK(panels.holdsAny());
  CHECK(panels.freeIn(PAGE) == PAGE);
  panels.release(Edge::RIGHT);
  CHECK_FALSE(panels.holdsAny());
  CHECK(panels.isOpen(Edge::RIGHT));
}

TEST_CASE("EdgePanels has only the panels added to it, and never opens another") {
  EdgePanels panels;
  panels.add(Edge::RIGHT, BUTTONS);
  CHECK(panels.has(Edge::RIGHT));
  CHECK_FALSE(panels.has(Edge::LEFT));
  panels.open(Edge::LEFT);
  CHECK_FALSE(panels.isOpen(Edge::LEFT));
  CHECK(panels.freeIn(PAGE) == PAGE);
}

TEST_CASE("EdgePanels leaves the whole page free and hides each panel just past its edge while all are closed") {
  const EdgePanels panels = threePanels();
  CHECK(panels.freeIn(PAGE) == PAGE);
  CHECK(panels.frameIn(Edge::RIGHT, PAGE) == PageRect(800, 0, 200, 1000));
  CHECK(panels.frameIn(Edge::LEFT, PAGE) == PageRect(-120, 0, 120, 1000));
  CHECK(panels.frameIn(Edge::BOTTOM, PAGE) == PageRect(0, 1000, 800, 300));
}

TEST_CASE("EdgePanels shows an open panel along its edge and leaves the rest of the page free") {
  EdgePanels panels = threePanels();
  panels.open(Edge::RIGHT);
  CHECK(panels.frameIn(Edge::RIGHT, PAGE) == PageRect(600, 0, 200, 1000));
  CHECK(panels.freeIn(PAGE) == PageRect(0, 0, 600, 1000));
}

TEST_CASE("EdgePanels leaves free what no open panel takes when several are open") {
  EdgePanels panels = threePanels();
  panels.open(Edge::RIGHT);
  panels.open(Edge::LEFT);
  CHECK(panels.freeIn(PAGE) == PageRect(120, 0, 480, 1000));
  panels.open(Edge::BOTTOM);
  CHECK(panels.freeIn(PAGE) == PageRect(120, 0, 480, 700));
}

TEST_CASE("EdgePanels puts the side panels, open or closed, above an open bottom panel, which spans the page") {
  EdgePanels panels = threePanels();
  panels.open(Edge::BOTTOM);
  panels.open(Edge::RIGHT);
  CHECK(panels.frameIn(Edge::BOTTOM, PAGE) == PageRect(0, 700, 800, 300));
  CHECK(panels.frameIn(Edge::RIGHT, PAGE) == PageRect(600, 0, 200, 700));
  CHECK(panels.frameIn(Edge::LEFT, PAGE) == PageRect(-120, 0, 120, 700));
}

TEST_CASE("EdgePanels gives a docked panel a strip of 14 points that faces the middle of the page, whose grip reaches over the gap before its keys, and the rest to its content") {
  const EdgePanels panels = threePanels();
  const PageRect   bounds(0, 0, 200, 1000);
  CHECK(panels.gripIn(Edge::RIGHT, bounds) == PageRect(0, 0, 18, 1000));
  CHECK(panels.contentIn(Edge::RIGHT, bounds) == PageRect(14, 0, 186, 1000));
}

TEST_CASE("EdgePanels tells which of its panels are overlays, laid over the page, and which are docked, the rest") {
  EdgePanels panels;
  panels.add(Edge::BOTTOM, KEYBOARD);
  panels.addOverlay(Edge::RIGHT, BUTTONS);
  CHECK(panels.has(Edge::RIGHT));
  CHECK(panels.isOverlay(Edge::RIGHT));
  CHECK_FALSE(panels.isOverlay(Edge::BOTTOM));
  CHECK_FALSE(panels.isOverlay(Edge::LEFT));
}

TEST_CASE("EdgePanels shows an open overlay panel along its edge, as a docked one, but leaves the page under it free") {
  EdgePanels panels;
  panels.addOverlay(Edge::RIGHT, BUTTONS);
  panels.open(Edge::RIGHT);
  CHECK(panels.frameIn(Edge::RIGHT, PAGE) == PageRect(600, 0, 200, 1000));
  CHECK(panels.freeIn(PAGE) == PAGE);
}

TEST_CASE("EdgePanels leaves free what the docked panels leave, whether an overlay panel is open or not") {
  EdgePanels panels;
  panels.add(Edge::BOTTOM, KEYBOARD);
  panels.add(Edge::LEFT, KEYSET);
  panels.addOverlay(Edge::RIGHT, BUTTONS);
  panels.open(Edge::RIGHT);
  panels.open(Edge::LEFT);
  panels.open(Edge::BOTTOM);
  CHECK(panels.freeIn(PAGE) == PageRect(120, 0, 680, 700));
  CHECK(panels.frameIn(Edge::RIGHT, PAGE) == PageRect(600, 0, 200, 700));
}

TEST_CASE("EdgePanels resizes a panel it has, which stays open and docked or laid over the page as it was") {
  EdgePanels panels = threePanels();
  panels.open(Edge::LEFT);
  panels.resize(Edge::LEFT, 80);
  panels.resize(Edge::RIGHT, 150);
  CHECK(panels.isOpen(Edge::LEFT));
  CHECK(panels.freeIn(PAGE) == PageRect(80, 0, 720, 1000));
  CHECK(panels.frameIn(Edge::RIGHT, PAGE) == PageRect(800, 0, 150, 1000));
}

TEST_CASE("EdgePanels resizes an overlay panel, which leaves the page under it free") {
  EdgePanels panels;
  panels.addOverlay(Edge::RIGHT, BUTTONS);
  panels.open(Edge::RIGHT);
  panels.resize(Edge::RIGHT, 150);
  CHECK(panels.isOverlay(Edge::RIGHT));
  CHECK(panels.frameIn(Edge::RIGHT, PAGE) == PageRect(650, 0, 150, 1000));
  CHECK(panels.freeIn(PAGE) == PAGE);
}

TEST_CASE("EdgePanels never adds a panel by resizing it") {
  EdgePanels panels;
  panels.resize(Edge::LEFT, 80);
  CHECK_FALSE(panels.has(Edge::LEFT));
}

TEST_CASE("EdgePanels grips an overlay panel by a narrower strip, as its content is over the page") {
  EdgePanels     panels;
  const PageRect bounds(0, 0, 417, 1000);
  panels.addOverlay(Edge::RIGHT, 417);
  CHECK(panels.gripIn(Edge::RIGHT, bounds) == PageRect(0, 0, 18, 1000));
  CHECK(panels.contentIn(Edge::RIGHT, bounds) == PageRect(18, 0, 399, 1000));
}

TEST_CASE("EdgePanels leaves uncovered what no open panel is over, those that cover the free page too") {
  EdgePanels panels;
  panels.add(Edge::BOTTOM, KEYBOARD);
  panels.addOverlay(Edge::RIGHT, BUTTONS);
  CHECK(panels.uncoveredIn(PAGE) == PAGE);
  panels.open(Edge::RIGHT);
  CHECK(panels.freeIn(PAGE) == PAGE);
  CHECK(panels.uncoveredIn(PAGE) == PageRect(0, 0, 600, 1000));
  panels.open(Edge::BOTTOM);
  CHECK(panels.uncoveredIn(PAGE) == PageRect(0, 0, 600, 700));
}

static EdgePanels withTheKeysetAlongTheBottom() {
  EdgePanels panels = threePanels();
  panels.lay(Edge::LEFT, Edge::BOTTOM);
  return panels;
}

TEST_CASE("EdgePanels lays the panel of an edge along another one, over the panel of that one if it is open") {
  EdgePanels panels = withTheKeysetAlongTheBottom();
  panels.open(Edge::LEFT);
  CHECK(panels.frameIn(Edge::LEFT, PAGE) == PageRect(0, 880, 800, 120));
  CHECK(panels.freeIn(PAGE) == PageRect(0, 0, 800, 880));
  panels.open(Edge::BOTTOM);
  CHECK(panels.frameIn(Edge::BOTTOM, PAGE) == PageRect(0, 700, 800, 300));
  CHECK(panels.frameIn(Edge::LEFT, PAGE) == PageRect(0, 580, 800, 120));
  CHECK(panels.freeIn(PAGE) == PageRect(0, 0, 800, 580));
  CHECK(panels.uncoveredIn(PAGE) == PageRect(0, 0, 800, 580));
}

TEST_CASE("EdgePanels puts the right panel above every open panel along the bottom") {
  EdgePanels panels = withTheKeysetAlongTheBottom();
  panels.open(Edge::LEFT);
  panels.open(Edge::RIGHT);
  CHECK(panels.frameIn(Edge::RIGHT, PAGE) == PageRect(600, 0, 200, 880));
}

TEST_CASE("EdgePanels hides a closed panel laid along the bottom under the page, not behind the open keyboard") {
  EdgePanels panels = withTheKeysetAlongTheBottom();
  panels.open(Edge::BOTTOM);
  CHECK(panels.frameIn(Edge::LEFT, PAGE) == PageRect(0, 1000, 800, 120));
}

TEST_CASE("EdgePanels grips a panel laid along the bottom by its top") {
  const EdgePanels panels = withTheKeysetAlongTheBottom();
  const PageRect   bounds(0, 0, 800, 120);
  CHECK(panels.gripIn(Edge::LEFT, bounds) == PageRect(0, 0, 800, 18));
  CHECK(panels.contentIn(Edge::LEFT, bounds) == PageRect(0, 14, 800, 106));
}

TEST_CASE("EdgePanels lays a panel back along its own edge") {
  EdgePanels panels = withTheKeysetAlongTheBottom();
  panels.lay(Edge::LEFT, Edge::LEFT);
  panels.open(Edge::LEFT);
  CHECK(panels.frameIn(Edge::LEFT, PAGE) == PageRect(0, 0, 120, 1000));
}
