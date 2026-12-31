#ifndef FocusArrangement_hpp
#define FocusArrangement_hpp

#include "room/AltoGroup.hpp"
#include "room/AltoPage.hpp"
#include "room/GroupRows.hpp"
#include "room/RoomArrangement.hpp"
#include "room/RowLanes.hpp"
#include "screen/ScreenScaling.hpp"

#include <vector>


class FocusArrangement : public RoomArrangement {
private:
  static constexpr double LEAST_THUMBNAIL_HEIGHT = 100;
  static constexpr double LEAST_THUMBNAIL_SHARE  = 0.25;
  static constexpr int    HALVINGS               = 30;

  const AltoPage               _page;
  const std::vector<AltoGroup> _groups;
  const int                    _focused;
  const RowLanes               _lanes;
  const ScreenScaling&         _scaling;
  const GroupRows              _focusedRow;
  const std::vector<GroupRows> _thumbnailRows;

  static std::vector<AltoGroup> groupsWithout(int machine, const std::vector<AltoGroup>& groups);

  double largestZoom(const TitlePlace& titles) const;

  double largestZoomWithThumbnails(const TitlePlace& titles) const;

  bool leavesRoomForTheThumbnails(double zoom, const TitlePlace& titles) const;

  int machineOfThumbnail(int thumbnail) const;

protected:
  ScreenPlacement placedWith(const TitlePlace& titles) const override;

public:
  FocusArrangement(const AltoPage& page, int machines, int focused, const ScreenScaling& scaling);

  FocusArrangement(const AltoPage& page, const std::vector<AltoGroup>& groups, int focused, const RowLanes& lanes, const ScreenScaling& scaling);

};


#endif
