#ifndef EdgeSwipe_hpp
#define EdgeSwipe_hpp

#include "panels/EdgePanels.hpp"
#include "panels/PagePoint.hpp"
#include "panels/PageRect.hpp"
#include "panels/PanelChange.hpp"


class EdgeSwipe {
private:
  static constexpr double EDGE_ZONE      = 44;
  static constexpr double SHORTEST_SWIPE = 48;

  const PagePoint _start;
  const PagePoint _move;

  bool goesOut(Edge edge) const;

  bool goesIn(Edge edge) const;

  bool goesFarEnough(Edge edge, double across) const;

  bool showsPanelOf(Edge edge, const EdgePanels& panels, const PageRect& page) const;

  bool hidesPanelOf(Edge edge, const EdgePanels& panels, const PageRect& page) const;

public:
  EdgeSwipe(const PagePoint& start, const PagePoint& move);

  PanelChange changeOf(const EdgePanels& panels, const PageRect& page) const;

};


#endif
