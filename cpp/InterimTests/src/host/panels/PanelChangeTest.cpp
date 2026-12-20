#include "doctest.h"

#include "panels/EdgePanels.hpp"
#include "panels/PanelChange.hpp"


TEST_CASE("PanelChange shows a panel, hides it, or changes nothing") {
  EdgePanels panels;
  panels.add(Edge::RIGHT, 200);
  PanelChange::show(Edge::RIGHT).applyTo(&panels);
  CHECK(panels.isOpen(Edge::RIGHT));
  PanelChange::none().applyTo(&panels);
  CHECK(panels.isOpen(Edge::RIGHT));
  PanelChange::hide(Edge::RIGHT).applyTo(&panels);
  CHECK_FALSE(panels.isOpen(Edge::RIGHT));
}

TEST_CASE("PanelChange is none only when it changes nothing") {
  CHECK(PanelChange::none().isNone());
  CHECK_FALSE(PanelChange::show(Edge::RIGHT).isNone());
  CHECK_FALSE(PanelChange::hide(Edge::RIGHT).isNone());
}

TEST_CASE("PanelChange is equal to another that does the same to the same edge") {
  CHECK(PanelChange::show(Edge::LEFT) == PanelChange::show(Edge::LEFT));
  CHECK_FALSE(PanelChange::show(Edge::LEFT) == PanelChange::show(Edge::RIGHT));
  CHECK_FALSE(PanelChange::show(Edge::LEFT) == PanelChange::hide(Edge::LEFT));
  CHECK(PanelChange::none() == PanelChange::none());
}
