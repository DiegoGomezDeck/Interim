#include "RoomArrangement.hpp"

RoomArrangement::RoomArrangement(const TitleBars& titleBars) :
  _titleBars(titleBars)
{
}

TitledScreen RoomArrangement::screenIn(const AltoPage& page, const PageRect& place, const AltoGroup& group, double zoom, const TitlePlace& titles) {
  const double   left    = group.leftOfTheAltoIn(place, zoom);
  const PageRect alto    = page.placed(left, place.minY(), zoom);
  const bool     isAlone = !group.isLargerThan(page.alto()) && !group.spreads();
  return TitledScreen(AltoFrames::ofTheScreen(alto).withGroup(isAlone ? alto : PageRect(alto.minX() - (left - place.minX()), alto.minY(), place.width(), place.height())), titles);
}

ScreenPlacement RoomArrangement::placement() const {
  const ScreenPlacement above  = placedWith(_titleBars.above());
  const ScreenPlacement turned = placedWith(_titleBars.turned());
  return isWorthTurning(above, turned) ? turned : above;
}

bool RoomArrangement::isWorthTurning(const ScreenPlacement& above, const ScreenPlacement& turned) const {
  return turned.isLargerThan(above);
}
