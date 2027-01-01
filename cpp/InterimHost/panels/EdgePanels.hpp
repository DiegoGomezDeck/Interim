#ifndef EdgePanels_hpp
#define EdgePanels_hpp

#include "panels/Edge.hpp"
#include "panels/PageRect.hpp"

#include <map>


class EdgePanels {
private:
  static constexpr double GAP_BEFORE_KEYS = 4;

  std::map<Edge, double> _thickness;
  std::map<Edge, Edge>   _sides;
  std::map<Edge, bool>   _open;
  std::map<Edge, bool>   _overlays;
  std::map<Edge, bool>   _held;

  PageRect roomFor(Edge edge, const PageRect& page) const;

  bool takesRoom(Edge edge) const;

  double gripOf(Edge edge) const;

  double reachOf(Edge edge) const;

public:
  static constexpr double GRIP         = 14;
  static constexpr double OVERLAY_GRIP = 18;

  void add(Edge edge, double thickness);

  void addOverlay(Edge edge, double thickness);

  void resize(Edge edge, double thickness);

  void lay(Edge edge, Edge side);

  Edge sideOf(Edge edge) const;

  bool has(Edge edge) const;

  bool isOverlay(Edge edge) const;

  bool isOpen(Edge edge) const;

  void open(Edge edge);

  void close(Edge edge);

  void hold(Edge edge, bool besideTheRoom);

  void release(Edge edge);

  bool holdsAny() const;

  PageRect frameIn(Edge edge, const PageRect& page) const;

  PageRect freeIn(const PageRect& page) const;

  PageRect uncoveredIn(const PageRect& page) const;

  PageRect gripIn(Edge edge, const PageRect& bounds) const;

  PageRect contentIn(Edge edge, const PageRect& bounds) const;

};


#endif
