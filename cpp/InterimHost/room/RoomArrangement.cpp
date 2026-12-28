#include "RoomArrangement.hpp"

RoomArrangement::RoomArrangement(const TitleBars& titleBars) :
  _titleBars(titleBars)
{
}

ScreenPlacement RoomArrangement::placement() const {
  const ScreenPlacement above  = placedWith(_titleBars.above());
  const ScreenPlacement turned = placedWith(_titleBars.turned());
  return isWorthTurning(above, turned) ? turned : above;
}

bool RoomArrangement::isWorthTurning(const ScreenPlacement& above, const ScreenPlacement& turned) const {
  return turned.isLargerThan(above);
}
