#ifndef EdgePanels_hpp
#define EdgePanels_hpp

#include "panels/Edge.hpp"
#include "panels/PageRect.hpp"

#include <map>
#include <set>


class EdgePanels {
private:
  static constexpr double OVERLAY_GRIP   = 18;
  static constexpr double TAB_WIDTH      = 24;
  static constexpr double TAB_HEIGHT     = 88;
  static constexpr double HEIGHT_OF_TABS = 0.6;

  std::map<Edge, double> _thickness;
  std::set<Edge>         _open;
  std::set<Edge>         _overlays;

  PageRect roomFor(Edge edge, const PageRect& page) const;

  double gripOf(Edge edge) const;

public:
  static constexpr double GRIP = 24;

  void add(Edge edge, double thickness);

  void addOverlay(Edge edge, double thickness);

  void resize(Edge edge, double thickness);

  bool has(Edge edge) const;

  bool isOverlay(Edge edge) const;

  bool isOpen(Edge edge) const;

  void open(Edge edge);

  void close(Edge edge);

  PageRect frameIn(Edge edge, const PageRect& page) const;

  PageRect freeIn(const PageRect& page) const;

  PageRect tabIn(const PageRect& page) const;

  PageRect gripIn(Edge edge, const PageRect& bounds) const;

  PageRect contentIn(Edge edge, const PageRect& bounds) const;

};


#endif
