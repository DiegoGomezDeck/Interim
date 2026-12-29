#include "AloneArrangement.hpp"

#include "room/ScreenRows.hpp"
#include "screen/AntialiasedScaling.hpp"

#include <algorithm>


AloneArrangement::AloneArrangement(const AltoPage& page, int machine) :
  RoomArrangement(page.titleBars()),
  _page(page),
  _machine(machine)
{
}

ScreenPlacement AloneArrangement::placement() const {
  const double      fitting = std::min(_page.rect().width() / _page.alto().width(), _page.rect().height() / _page.alto().height());
  const PageRect    frame   = _page.centred(_page.zoomFor(AntialiasedScaling(), fitting));
  const double      beside  = frame.minX() - _page.rect().minX();
  const double      above   = frame.minY() - _page.rect().minY();
  const TitlePlace& titles  = beside >= above ? _page.titleBars().turned() : _page.titleBars().above();
  if (titles.fitsBeside(frame, _page.rect())) {
    return placed(fitting, titles);
  }
  return RoomArrangement::placement();
}

ScreenPlacement AloneArrangement::placedWith(const TitlePlace& titles) const {
  return placed(ScreenRows(1, 1).zoomIn(_page, titles, RowLanes::none()), titles);
}

ScreenPlacement AloneArrangement::placed(double fitting, const TitlePlace& titles) const {
  const double zoom = _page.zoomFor(AntialiasedScaling(), fitting);
  return ScreenPlacement({ { _machine, TitledScreen(_page.centredWithTitle(zoom, titles), titles) } }, zoom);
}
