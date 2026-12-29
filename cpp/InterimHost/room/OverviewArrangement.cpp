#include "OverviewArrangement.hpp"

#include "screen/AntialiasedScaling.hpp"

#include <map>
#include <vector>


OverviewArrangement::OverviewArrangement(const AltoPage& page, int machines) :
  OverviewArrangement(page, machines, RowLanes::none())
{
}

OverviewArrangement::OverviewArrangement(const AltoPage& page, int machines, const RowLanes& lanes) :
  RoomArrangement(page.titleBars()),
  _page(page),
  _machines(machines),
  _lanes(lanes)
{
}

ScreenRows OverviewArrangement::largestRows(const TitlePlace& titles) const {
  const std::vector<ScreenRows> candidates = ScreenRows::of(_machines);
  size_t                        largest    = 0;
  for (size_t index = 1; index < candidates.size(); index++) {
    if (candidates[index].zoomIn(_page, titles, _lanes) > candidates[largest].zoomIn(_page, titles, _lanes)) {
      largest = index;
    }
  }
  return candidates[largest];
}

bool OverviewArrangement::isWorthTurning(const ScreenPlacement& above, const ScreenPlacement& turned) const {
  const bool keepsTheRows = largestRows(_page.titleBars().above()).rows() == largestRows(_page.titleBars().turned()).rows();
  return keepsTheRows ? turned.isLargerThan(above) : turned.zoom() >= LEAST_GROWTH_FOR_OTHER_ROWS * above.zoom();
}

ScreenPlacement OverviewArrangement::placedWith(const TitlePlace& titles) const {
  const ScreenRows            rows    = largestRows(titles);
  const double                zoom    = _page.zoomFor(AntialiasedScaling(), rows.zoomIn(_page, titles, _lanes));
  std::map<int, TitledScreen> screens;
  int                         machine = 0;
  for (const PageRect& frame : rows.spreadIn(_page, zoom, titles, _lanes)) {
    screens.insert({ machine++, TitledScreen(frame, titles) });
  }
  return ScreenPlacement(screens, zoom);
}
