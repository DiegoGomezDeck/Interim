#ifndef TurnedTitle_hpp
#define TurnedTitle_hpp

#include "room/TitlePlace.hpp"


class TurnedTitle : public TitlePlace {
public:
  bool isTurned() const override;

  double gapBeside() const override;

  double gapAbove() const override;

  PageRect titleOf(const PageRect& screen) const override;

};


#endif
