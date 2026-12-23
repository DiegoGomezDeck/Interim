#ifndef OverviewArrangement_hpp
#define OverviewArrangement_hpp

#include "room/AltoPage.hpp"
#include "room/RoomArrangement.hpp"
#include "room/ScreenRows.hpp"


class OverviewArrangement : public RoomArrangement {
private:
  static constexpr double LEAST_GROWTH_FOR_OTHER_ROWS = 1.1;

  const AltoPage _page;
  const int      _machines;

  ScreenRows largestRows(const TitlePlace& titles) const;

protected:
  ScreenPlacement placedWith(const TitlePlace& titles) const override;

  bool isWorthTurning(const ScreenPlacement& above, const ScreenPlacement& turned) const override;

public:
  OverviewArrangement(const AltoPage& page, int machines);

};


#endif
