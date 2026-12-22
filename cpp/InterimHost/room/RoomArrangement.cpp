#include "RoomArrangement.hpp"

ScreenPlacement RoomArrangement::placement() const {
  const ScreenPlacement above  = placedWith(TitlePlace::above());
  const ScreenPlacement turned = placedWith(TitlePlace::turned());
  return turned.isLargerThan(above) ? turned : above;
}
