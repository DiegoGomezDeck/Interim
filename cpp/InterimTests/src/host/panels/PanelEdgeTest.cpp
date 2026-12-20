#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/Edge.hpp"
#include "panels/PanelEdge.hpp"


static const PageRect PAGE(0, 0, 800, 1000);
static const double   THICKNESS = 100;
static const double   GRIP      = 20;

TEST_CASE("PanelEdge of the right edge takes a strip off the right of a page, puts it just past it and leaves the rest") {
  const PanelEdge& right = PanelEdge::of(Edge::RIGHT);
  CHECK(right.stripOf(PAGE, THICKNESS) == PageRect(700, 0, 100, 1000));
  CHECK(right.stripBeyond(PAGE, THICKNESS) == PageRect(800, 0, 100, 1000));
  CHECK(right.remainderOf(PAGE, THICKNESS) == PageRect(0, 0, 700, 1000));
}

TEST_CASE("PanelEdge of the left edge takes a strip off the left of a page, puts it just before it and leaves the rest") {
  const PanelEdge& left = PanelEdge::of(Edge::LEFT);
  CHECK(left.stripOf(PAGE, THICKNESS) == PageRect(0, 0, 100, 1000));
  CHECK(left.stripBeyond(PAGE, THICKNESS) == PageRect(-100, 0, 100, 1000));
  CHECK(left.remainderOf(PAGE, THICKNESS) == PageRect(100, 0, 700, 1000));
}

TEST_CASE("PanelEdge of the bottom edge takes a strip off the bottom of a page, puts it just under it and leaves the rest") {
  const PanelEdge& bottom = PanelEdge::of(Edge::BOTTOM);
  CHECK(bottom.stripOf(PAGE, THICKNESS) == PageRect(0, 900, 800, 100));
  CHECK(bottom.stripBeyond(PAGE, THICKNESS) == PageRect(0, 1000, 800, 100));
  CHECK(bottom.remainderOf(PAGE, THICKNESS) == PageRect(0, 0, 800, 900));
}

TEST_CASE("PanelEdge grips a panel by the strip that faces the middle of the page and leaves the rest to its content") {
  const PageRect panel(0, 0, 100, 1000);
  const PageRect wide(0, 0, 800, 100);
  CHECK(PanelEdge::of(Edge::RIGHT).gripOf(panel, GRIP) == PageRect(0, 0, 20, 1000));
  CHECK(PanelEdge::of(Edge::RIGHT).contentOf(panel, GRIP) == PageRect(20, 0, 80, 1000));
  CHECK(PanelEdge::of(Edge::LEFT).gripOf(panel, GRIP) == PageRect(80, 0, 20, 1000));
  CHECK(PanelEdge::of(Edge::LEFT).contentOf(panel, GRIP) == PageRect(0, 0, 80, 1000));
  CHECK(PanelEdge::of(Edge::BOTTOM).gripOf(wide, GRIP) == PageRect(0, 0, 800, 20));
  CHECK(PanelEdge::of(Edge::BOTTOM).contentOf(wide, GRIP) == PageRect(0, 20, 800, 80));
}

TEST_CASE("PanelEdge measures how far a move goes out through its edge and how far along it") {
  const PagePoint move(30, -40);
  CHECK(PanelEdge::of(Edge::RIGHT).outwardOf(move) == 30);
  CHECK(PanelEdge::of(Edge::RIGHT).alongOf(move) == 40);
  CHECK(PanelEdge::of(Edge::LEFT).outwardOf(move) == -30);
  CHECK(PanelEdge::of(Edge::LEFT).alongOf(move) == 40);
  CHECK(PanelEdge::of(Edge::BOTTOM).outwardOf(move) == -40);
  CHECK(PanelEdge::of(Edge::BOTTOM).alongOf(move) == 30);
}

TEST_CASE("PanelEdge measures how far inside the page a point is from its edge") {
  const PagePoint point(30, 900);
  CHECK(PanelEdge::of(Edge::RIGHT).distanceInside(PAGE, point) == 770);
  CHECK(PanelEdge::of(Edge::LEFT).distanceInside(PAGE, point) == 30);
  CHECK(PanelEdge::of(Edge::BOTTOM).distanceInside(PAGE, point) == 100);
}
