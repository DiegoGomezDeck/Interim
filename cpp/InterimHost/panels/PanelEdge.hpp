#ifndef PanelEdge_hpp
#define PanelEdge_hpp

#include "panels/Edge.hpp"
#include "panels/PagePoint.hpp"
#include "panels/PageRect.hpp"


class PanelEdge {
public:
  static const PanelEdge& of(Edge edge);

  virtual ~PanelEdge() {
  }

  virtual PageRect stripOf(const PageRect& rect, double thickness) const = 0;

  virtual PageRect stripBeyond(const PageRect& rect, double thickness) const = 0;

  virtual PageRect remainderOf(const PageRect& rect, double thickness) const = 0;

  virtual PageRect gripOf(const PageRect& panel, double thickness) const = 0;

  virtual PageRect contentOf(const PageRect& panel, double thickness) const = 0;

  virtual double outwardOf(const PagePoint& move) const = 0;

  virtual double alongOf(const PagePoint& move) const = 0;

  virtual double distanceInside(const PageRect& page, const PagePoint& point) const = 0;

};


#endif
