#include "doctest.h"

#include "panels/EdgePanels.hpp"
#include "panels/EdgeSwipe.hpp"


static const PageRect PAGE(0, 0, 800, 1000);

static EdgePanels threePanels() {
  EdgePanels panels;
  panels.add(Edge::BOTTOM, 300);
  panels.add(Edge::LEFT, 120);
  panels.add(Edge::RIGHT, 200);
  return panels;
}

static PanelChange changeOf(const EdgeSwipe& swipe, const EdgePanels& panels) {
  return swipe.changeOf(panels, PAGE);
}

TEST_CASE("EdgeSwipe from an edge towards the middle of the page shows the panel of that edge") {
  const EdgePanels panels = threePanels();
  CHECK(changeOf(EdgeSwipe(PagePoint(790, 500), PagePoint(-60, 5)), panels) == PanelChange::show(Edge::RIGHT));
  CHECK(changeOf(EdgeSwipe(PagePoint(5, 500), PagePoint(60, -5)), panels) == PanelChange::show(Edge::LEFT));
  CHECK(changeOf(EdgeSwipe(PagePoint(400, 995), PagePoint(5, -60)), panels) == PanelChange::show(Edge::BOTTOM));
}

TEST_CASE("EdgeSwipe changes nothing until it has gone far enough") {
  CHECK(changeOf(EdgeSwipe(PagePoint(790, 500), PagePoint(-30, 0)), threePanels()).isNone());
}

TEST_CASE("EdgeSwipe changes nothing when it goes more along the edge than away from it") {
  CHECK(changeOf(EdgeSwipe(PagePoint(790, 500), PagePoint(-60, 80)), threePanels()).isNone());
}

TEST_CASE("EdgeSwipe changes nothing when it starts away from the edges, as the fingers move the mouse there") {
  CHECK(changeOf(EdgeSwipe(PagePoint(600, 500), PagePoint(-100, 0)), threePanels()).isNone());
}

TEST_CASE("EdgeSwipe changes nothing at an edge with no panel") {
  EdgePanels panels;
  panels.add(Edge::RIGHT, 200);
  CHECK(changeOf(EdgeSwipe(PagePoint(5, 500), PagePoint(60, 0)), panels).isNone());
}

TEST_CASE("EdgeSwipe on an open panel back towards its edge hides it") {
  EdgePanels panels = threePanels();
  panels.open(Edge::RIGHT);
  CHECK(changeOf(EdgeSwipe(PagePoint(610, 500), PagePoint(60, 0)), panels) == PanelChange::hide(Edge::RIGHT));
}

TEST_CASE("EdgeSwipe towards an edge hides nothing when it starts off the open panel") {
  EdgePanels panels = threePanels();
  panels.open(Edge::RIGHT);
  CHECK(changeOf(EdgeSwipe(PagePoint(500, 500), PagePoint(60, 0)), panels).isNone());
}

TEST_CASE("EdgeSwipe from the edge of an open panel changes nothing, as it is already shown") {
  EdgePanels panels = threePanels();
  panels.open(Edge::RIGHT);
  CHECK(changeOf(EdgeSwipe(PagePoint(790, 500), PagePoint(-60, 0)), panels).isNone());
}

TEST_CASE("EdgeSwipe shows a panel laid along another edge from its own edge, and hides it towards the one it is along") {
  EdgePanels panels = threePanels();
  panels.lay(Edge::LEFT, Edge::BOTTOM);
  CHECK(changeOf(EdgeSwipe(PagePoint(5, 500), PagePoint(60, 0)), panels) == PanelChange::show(Edge::LEFT));
  panels.open(Edge::LEFT);
  CHECK(changeOf(EdgeSwipe(PagePoint(400, 890), PagePoint(0, 60)), panels) == PanelChange::hide(Edge::LEFT));
  CHECK(changeOf(EdgeSwipe(PagePoint(400, 890), PagePoint(-60, 0)), panels).isNone());
}

TEST_CASE("EdgeSwipe changes nothing while a panel is held") {
  EdgePanels panels;
  panels.addOverlay(Edge::RIGHT, 200);
  panels.add(Edge::BOTTOM, 300);
  panels.open(Edge::RIGHT);
  panels.hold(Edge::RIGHT, true);
  CHECK(EdgeSwipe(PagePoint(700, 500), PagePoint(90, 0)).changeOf(panels, PageRect(0, 0, 800, 1000)).isNone());
  CHECK(EdgeSwipe(PagePoint(400, 999), PagePoint(0, -90)).changeOf(panels, PageRect(0, 0, 800, 1000)).isNone());
  panels.release(Edge::RIGHT);
  CHECK_FALSE(EdgeSwipe(PagePoint(700, 500), PagePoint(90, 0)).changeOf(panels, PageRect(0, 0, 800, 1000)).isNone());
}
