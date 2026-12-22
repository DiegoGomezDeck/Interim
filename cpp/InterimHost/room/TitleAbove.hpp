#ifndef TitleAbove_hpp
#define TitleAbove_hpp

#include "room/TitlePlace.hpp"


class TitleAbove : public TitlePlace {
public:
  bool isTurned() const override;

  double gapBeside() const override;

  double gapAbove() const override;

  PageRect titleOf(const PageRect& screen) const override;

};


#endif
