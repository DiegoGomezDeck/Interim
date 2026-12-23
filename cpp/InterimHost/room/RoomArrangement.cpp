#include "RoomArrangement.hpp"

ScreenPlacement RoomArrangement::placement() const {
  const ScreenPlacement above  = placedWith(TitlePlace::above());
  const ScreenPlacement turned = placedWith(TitlePlace::turned());
  return isWorthTurning(above, turned) ? turned : above;
}

bool RoomArrangement::isWorthTurning(const ScreenPlacement& above, const ScreenPlacement& turned) const {
  return turned.isLargerThan(above);
}
