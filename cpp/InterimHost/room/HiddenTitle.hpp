#ifndef HiddenTitle_hpp
#define HiddenTitle_hpp

#include "room/TitlePlace.hpp"


class HiddenTitle : public TitlePlace {
private:
  const TitlePlace& _title;

public:
  explicit HiddenTitle(const TitlePlace& title);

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
