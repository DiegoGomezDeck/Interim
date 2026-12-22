#include "OverviewArrangement.hpp"

#include "room/ScreenRows.hpp"
#include "screen/AntialiasedScaling.hpp"

#include <algorithm>
#include <map>
#include <vector>


OverviewArrangement::OverviewArrangement(const AltoPage& page, int machines) :
  _page(page),
  _machines(machines)
{
}

ScreenPlacement OverviewArrangement::placedWith(const TitlePlace& titles) const {
  const std::vector<ScreenRows> candidates = ScreenRows::of(_machines);
  const ScreenRows              rows       = *std::max_element(candidates.begin(), candidates.end(), [this, &titles](const ScreenRows& one, const ScreenRows& other) {
    return one.zoomIn(_page, titles) < other.zoomIn(_page, titles);
  });
  const double                  zoom       = _page.zoomFor(AntialiasedScaling(), rows.zoomIn(_page, titles));
  std::map<int, PageRect>       frames;
  int                           machine    = 0;
  for (const PageRect& frame : rows.spreadIn(_page, zoom)) {
    frames.insert({ machine++, frame });
  }
  return ScreenPlacement(frames, titles, zoom);
}
