#ifndef EdgePanels_hpp
#define EdgePanels_hpp

#include "panels/Edge.hpp"
#include "panels/PageRect.hpp"

#include <map>
#include <set>


class EdgePanels {
private:
  std::map<Edge, double> _thickness;
  std::set<Edge>         _open;
  std::set<Edge>         _overlays;
  std::set<Edge>         _pinned;

  PageRect roomFor(Edge edge, const PageRect& page) const;

public:
  static constexpr double GRIP = 24;

  void add(Edge edge, double thickness);

  void addOverlay(Edge edge, double thickness);

  void resize(Edge edge, double thickness);

  bool has(Edge edge) const;

  bool isOverlay(Edge edge) const;

  bool isOpen(Edge edge) const;

  bool isPinned(Edge edge) const;

  void open(Edge edge);

  void close(Edge edge);

  void pin(Edge edge);

  void unpin(Edge edge);

  PageRect frameIn(Edge edge, const PageRect& page) const;

  PageRect freeIn(const PageRect& page) const;

  PageRect gripIn(Edge edge, const PageRect& bounds) const;

  PageRect contentIn(Edge edge, const PageRect& bounds) const;

};


#endif
