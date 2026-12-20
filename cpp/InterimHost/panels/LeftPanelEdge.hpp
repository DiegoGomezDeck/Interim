#ifndef LeftPanelEdge_hpp
#define LeftPanelEdge_hpp

#include "panels/PanelEdge.hpp"


class LeftPanelEdge : public PanelEdge {
public:
  PageRect stripOf(const PageRect& rect, double thickness) const override;

  PageRect stripBeyond(const PageRect& rect, double thickness) const override;

  PageRect remainderOf(const PageRect& rect, double thickness) const override;

  PageRect gripOf(const PageRect& panel, double thickness) const override;

  PageRect contentOf(const PageRect& panel, double thickness) const override;

  double outwardOf(const PagePoint& move) const override;

  double alongOf(const PagePoint& move) const override;

  double distanceInside(const PageRect& page, const PagePoint& point) const override;

};


#endif
