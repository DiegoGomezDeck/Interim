#include "OverviewArrangement.hpp"

#include "SharedConversions.hpp"
#include "screen/AntialiasedScaling.hpp"

#include <map>


static const AntialiasedScaling FILLING;

OverviewArrangement::OverviewArrangement(const AltoPage& page, int machines) :
  OverviewArrangement(page, machines, RowLanes::none())
{
}

OverviewArrangement::OverviewArrangement(const AltoPage& page, int machines, const RowLanes& lanes) :
  OverviewArrangement(page, equalGroups(machines, AltoGroup::of(page.alto())), lanes, FILLING)
{
}

OverviewArrangement::OverviewArrangement(const AltoPage& page, const std::vector<AltoGroup>& groups, const RowLanes& lanes, const ScreenScaling& scaling) :
  RoomArrangement(page.titleBars()),
  _page(page),
  _groups(groups),
  _lanes(lanes),
  _scaling(scaling)
{
}

std::vector<AltoGroup> OverviewArrangement::equalGroups(int machines, const AltoGroup& group) {
  std::vector<AltoGroup> groups;
  for (int machine = 0; machine < machines; machine++) {
    groups.push_back(group);
  }
  return groups;
}

GroupRows OverviewArrangement::largestRows(const TitlePlace& titles) const {
  const std::vector<GroupRows> candidates = GroupRows::of(_groups);
  size_t                       largest    = 0;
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
  const GroupRows             rows    = largestRows(titles);
  const double                zoom    = _page.zoomFor(_scaling, rows.zoomIn(_page, titles, _lanes));
  std::map<int, TitledScreen> screens;
  int                         machine = 0;
  for (const PageRect& group : rows.spreadIn(_page, zoom, titles, _lanes)) {
    const AltoGroup& asked   = _groups[SharedConversions::toIndex(machine)];
    const double     left    = asked.leftOfTheAltoIn(group, zoom);
    const PageRect   alto    = _page.placed(left, group.minY(), zoom);
    const bool       isAlone = !asked.isLargerThan(_page.alto()) && !asked.spreads();
    screens.insert({ machine++, TitledScreen(AltoFrames::ofTheScreen(alto).withGroup(isAlone ? alto : PageRect(alto.minX() - (left - group.minX()), alto.minY(), group.width(), group.height())), titles) });
  }
  return ScreenPlacement(screens, zoom);
}
