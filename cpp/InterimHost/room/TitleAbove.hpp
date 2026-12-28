#ifndef TitleAbove_hpp
#define TitleAbove_hpp

#include "room/TitlePlace.hpp"


class TitleAbove : public TitlePlace {
public:
  bool isTurned() const override;

  double gapBeside() const override;

  double gapAbove() const override;

  double spaceBeside() const override;

  double spaceAbove() const override;

  double leastMarginBeside() const override;

  double leastMarginAbove() const override;

  PageRect titleOf(const PageRect& screen) const override;

};


#endif
