#ifndef OverviewArrangement_hpp
#define OverviewArrangement_hpp

#include "room/AltoGroup.hpp"
#include "room/AltoPage.hpp"
#include "room/GroupRows.hpp"
#include "room/RoomArrangement.hpp"
#include "room/RowLanes.hpp"
#include "screen/ScreenScaling.hpp"

#include <vector>


class OverviewArrangement : public RoomArrangement {
private:
  static constexpr double LEAST_GROWTH_FOR_OTHER_ROWS = 1.1;

  const AltoPage               _page;
  const std::vector<AltoGroup> _groups;
  const RowLanes               _lanes;
  const ScreenScaling&         _scaling;

  static std::vector<AltoGroup> equalGroups(int machines, const AltoGroup& group);

  GroupRows largestRows(const TitlePlace& titles) const;

protected:
  ScreenPlacement placedWith(const TitlePlace& titles) const override;

  bool isWorthTurning(const ScreenPlacement& above, const ScreenPlacement& turned) const override;

public:
  OverviewArrangement(const AltoPage& page, int machines);

  OverviewArrangement(const AltoPage& page, int machines, const RowLanes& lanes);

  OverviewArrangement(const AltoPage& page, const std::vector<AltoGroup>& groups, const RowLanes& lanes, const ScreenScaling& scaling);

};


#endif
