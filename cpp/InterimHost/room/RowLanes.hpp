#ifndef RowLanes_hpp
#define RowLanes_hpp

#include "panels/PageRect.hpp"


class RowLanes {
private:
  double _above;
  double _below;

public:
  RowLanes(double above, double below);

  static RowLanes none();

  double above() const;

  double below() const;

  double height() const;

  PageRect between(const PageRect& page) const;

};


#endif
