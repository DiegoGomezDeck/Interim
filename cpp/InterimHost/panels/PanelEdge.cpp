#include "PanelEdge.hpp"

#include "panels/BottomPanelEdge.hpp"
#include "panels/LeftPanelEdge.hpp"
#include "panels/RightPanelEdge.hpp"


static const BottomPanelEdge BOTTOM;
static const LeftPanelEdge   LEFT;
static const RightPanelEdge  RIGHT;

const PanelEdge& PanelEdge::of(Edge edge) {
  switch (edge) {
    case Edge::BOTTOM:
      return BOTTOM;
    case Edge::LEFT:
      return LEFT;
    case Edge::RIGHT:
      return RIGHT;
  }
  return BOTTOM;
}
