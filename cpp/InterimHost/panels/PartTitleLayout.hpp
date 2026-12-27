#ifndef PartTitleLayout_hpp
#define PartTitleLayout_hpp

#include "panels/PageRect.hpp"


class PartTitleLayout {
private:
  static constexpr double SIDE    = 14;
  static constexpr double ICON    = 20;
  static constexpr double CHEVRON = 16;
  static constexpr double GAP     = 10;

  const double _width;

  static PageRect centred(double left, double side);

  double nameLeft() const;

  double textsEnd() const;

public:
  explicit PartTitleLayout(double width);

  PageRect iconFrame() const;

  PageRect nameFrame(double nameWidth) const;

  PageRect detailFrame(double nameWidth) const;

  PageRect chevronFrame() const;

};


#endif
