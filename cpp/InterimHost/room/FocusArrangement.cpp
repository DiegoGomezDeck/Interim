#include "FocusArrangement.hpp"

#include "SharedConversions.hpp"
#include "room/ThumbnailRows.hpp"
#include "screen/AntialiasedScaling.hpp"

#include <algorithm>
#include <map>
#include <optional>
#include <vector>


FocusArrangement::FocusArrangement(const AltoPage& page, int machines, int focused, const ScreenScaling& scaling) :
  FocusArrangement(page, AltoGroup::equalTo(AltoGroup::of(page.alto()), machines), focused, RowLanes::none(), scaling)
{
}

FocusArrangement::FocusArrangement(const AltoPage& page, const std::vector<AltoGroup>& groups, int focused, const RowLanes& lanes, const ScreenScaling& scaling) :
  RoomArrangement(page.titleBars()),
  _page(page),
  _groups(groups),
  _focused(focused),
  _lanes(lanes),
  _scaling(scaling),
  _focusedRow(GroupRows::evenOf({ groups[SharedConversions::toIndex(focused)] }).front()),
  _thumbnailRows(GroupRows::evenOf(groupsWithout(focused, groups)))
{
}

std::vector<AltoGroup> FocusArrangement::groupsWithout(int machine, const std::vector<AltoGroup>& groups) {
  std::vector<AltoGroup> others;
  for (int other = 0; other < SharedConversions::toInt(groups.size()); other++) {
    if (other != machine) {
      others.push_back(groups[SharedConversions::toIndex(other)]);
    }
  }
  return others;
}

ScreenPlacement FocusArrangement::placedWith(const TitlePlace& titles) const {
  const double                       zoom       = _page.zoomFor(_scaling, largestZoomWithThumbnails(titles));
  const AltoGroup&                   focused    = _groups[SharedConversions::toIndex(_focused)];
  const std::optional<ThumbnailRows> thumbnails = ThumbnailRows::largest(_page, _focusedRow, zoom, titles, _thumbnailRows, _lanes);
  if (!thumbnails.has_value()) {
    return ScreenPlacement(_focused, screenIn(_page, _focusedRow.spreadIn(_page, zoom, titles, _lanes).front(), focused, zoom, titles), zoom);
  }
  const double                thumbnailZoom = _page.zoomFor(AntialiasedScaling(), std::min(thumbnails->zoom(), zoom));
  std::map<int, TitledScreen> screens;
  screens.insert({ _focused, screenIn(_page, thumbnails->focusedGroup(thumbnailZoom), focused, zoom, titles) });
  int thumbnail = 0;
  for (const PageRect& place : thumbnails->groups(thumbnailZoom)) {
    const int machine = machineOfThumbnail(thumbnail++);
    screens.insert({ machine, screenIn(_page, place, _groups[SharedConversions::toIndex(machine)], thumbnailZoom, thumbnails->titles()) });
  }
  return ScreenPlacement(screens, zoom);
}

double FocusArrangement::largestZoom(const TitlePlace& titles) const {
  return std::max(0.0, _focusedRow.zoomIn(_page, titles, _lanes));
}

double FocusArrangement::largestZoomWithThumbnails(const TitlePlace& titles) const {
  double tooLarge = largestZoom(titles);
  if (leavesRoomForTheThumbnails(tooLarge, titles)) {
    return tooLarge;
  }
  double fitting = 0;
  for (int halving = 0; halving < HALVINGS; halving++) {
    const double middle = (fitting + tooLarge) / 2;
    if (leavesRoomForTheThumbnails(middle, titles)) {
      fitting = middle;
    }
    else {
      tooLarge = middle;
    }
  }
  return fitting;
}

bool FocusArrangement::leavesRoomForTheThumbnails(double zoom, const TitlePlace& titles) const {
  if (_thumbnailRows.empty()) {
    return true;
  }
  const std::optional<ThumbnailRows> thumbnails = ThumbnailRows::largest(_page, _focusedRow, zoom, titles, _thumbnailRows, _lanes);
  return thumbnails.has_value() && thumbnails->zoom() >= std::min(LEAST_THUMBNAIL_HEIGHT / _page.alto().height(), zoom * LEAST_THUMBNAIL_SHARE);
}

int FocusArrangement::machineOfThumbnail(int thumbnail) const {
  return thumbnail < _focused ? thumbnail : thumbnail + 1;
}
