#include "OverviewArrangement.hpp"

#include "screen/AntialiasedScaling.hpp"

#include <algorithm>
#include <map>
#include <vector>


OverviewArrangement::OverviewArrangement(const AltoPage& page, int machines) :
  _page(page),
  _machines(machines)
{
}

ScreenRows OverviewArrangement::largestRows(const TitlePlace& titles) const {
  const std::vector<ScreenRows> candidates = ScreenRows::of(_machines);
  return *std::max_element(candidates.begin(), candidates.end(), [this, &titles](const ScreenRows& one, const ScreenRows& other) {
    return one.zoomIn(_page, titles) < other.zoomIn(_page, titles);
  });
}

bool OverviewArrangement::isWorthTurning(const ScreenPlacement& above, const ScreenPlacement& turned) const {
  const bool keepsTheRows = largestRows(TitlePlace::above()).rows() == largestRows(TitlePlace::turned()).rows();
  return keepsTheRows ? turned.isLargerThan(above) : turned.zoom() >= LEAST_GROWTH_FOR_OTHER_ROWS * above.zoom();
}

ScreenPlacement OverviewArrangement::placedWith(const TitlePlace& titles) const {
  const ScreenRows            rows    = largestRows(titles);
  const double                zoom    = _page.zoomFor(AntialiasedScaling(), rows.zoomIn(_page, titles));
  std::map<int, TitledScreen> screens;
  int                         machine = 0;
  for (const PageRect& frame : rows.spreadIn(_page, zoom)) {
    screens.insert({ machine++, TitledScreen(frame, titles) });
  }
  return ScreenPlacement(screens, zoom);
}
