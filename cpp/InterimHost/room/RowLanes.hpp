#ifndef RowLanes_hpp
#define RowLanes_hpp

#include "panels/PageRect.hpp"


class RowLanes {
private:
  double _above;
  double _below;
  double _beside;

public:
  RowLanes(double above, double below, double beside);

  static RowLanes none();

  double above() const;

  double below() const;

  double beside() const;

  double height() const;

  PageRect between(const PageRect& page) const;

};


#endif
