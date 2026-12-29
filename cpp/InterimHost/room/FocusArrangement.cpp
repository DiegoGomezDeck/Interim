#include "FocusArrangement.hpp"

#include "SharedConversions.hpp"
#include "room/ScreenRows.hpp"
#include "room/ThumbnailRows.hpp"
#include "screen/AntialiasedScaling.hpp"

#include <algorithm>
#include <map>
#include <optional>
#include <vector>


FocusArrangement::FocusArrangement(const AltoPage& page, int machines, int focused, const ScreenScaling& scaling) :
  RoomArrangement(page.titleBars()),
  _page(page),
  _machines(machines),
  _focused(focused),
  _scaling(scaling)
{
}

ScreenPlacement FocusArrangement::placedWith(const TitlePlace& titles) const {
  const double                       zoom       = _page.zoomFor(_scaling, largestZoomWithThumbnails(titles));
  const std::optional<ThumbnailRows> thumbnails = ThumbnailRows::largest(_page, zoom, titles, _machines - 1);
  if (!thumbnails.has_value()) {
    return ScreenPlacement({ { _focused, TitledScreen(_page.centredWithTitle(zoom, titles), titles) } }, zoom);
  }
  const double                thumbnailZoom = _page.zoomFor(AntialiasedScaling(), std::min(thumbnails->zoom(), zoom));
  const std::vector<PageRect> places        = thumbnails->frames(thumbnailZoom);
  std::map<int, TitledScreen> screens       = { { _focused, TitledScreen(thumbnails->focusedFrame(thumbnailZoom), titles) } };
  for (int thumbnail = 0; thumbnail < _machines - 1; thumbnail++) {
    screens.insert({ machineOfThumbnail(thumbnail), TitledScreen(places.at(SharedConversions::toIndex(thumbnail)), thumbnails->titles()) });
  }
  return ScreenPlacement(screens, zoom);
}

double FocusArrangement::largestZoom(const TitlePlace& titles) const {
  return std::max(0.0, ScreenRows(1, 1).zoomIn(_page, titles, RowLanes::none()));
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
  if (_machines == 1) {
    return true;
  }
  const std::optional<ThumbnailRows> thumbnails = ThumbnailRows::largest(_page, zoom, titles, _machines - 1);
  return thumbnails.has_value() && thumbnails->zoom() >= std::min(LEAST_THUMBNAIL_HEIGHT / _page.alto().height(), zoom * LEAST_THUMBNAIL_SHARE);
}

int FocusArrangement::machineOfThumbnail(int thumbnail) const {
  return thumbnail < _focused ? thumbnail : thumbnail + 1;
}
