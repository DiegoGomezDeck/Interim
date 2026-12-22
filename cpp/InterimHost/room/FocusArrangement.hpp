#ifndef FocusArrangement_hpp
#define FocusArrangement_hpp

#include "room/AltoPage.hpp"
#include "room/RoomArrangement.hpp"
#include "screen/ScreenScaling.hpp"


class FocusArrangement : public RoomArrangement {
private:
  static constexpr double LEAST_THUMBNAIL_HEIGHT = 100;
  static constexpr double LEAST_THUMBNAIL_SHARE  = 0.25;
  static constexpr int    HALVINGS               = 60;

  const AltoPage       _page;
  const int            _machines;
  const int            _focused;
  const ScreenScaling& _scaling;

  double largestZoom(const TitlePlace& titles) const;

  double largestZoomWithThumbnails(const TitlePlace& titles) const;

  bool leavesRoomForTheThumbnails(double zoom, const TitlePlace& titles) const;

  int machineOfThumbnail(int thumbnail) const;

protected:
  ScreenPlacement placedWith(const TitlePlace& titles) const override;

public:
  FocusArrangement(const AltoPage& page, int machines, int focused, const ScreenScaling& scaling);

};


#endif
