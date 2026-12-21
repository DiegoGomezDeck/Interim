#ifndef FocusLayout_hpp
#define FocusLayout_hpp

#include "panels/PagePoint.hpp"
#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"
#include "room/RoomLayout.hpp"
#include "room/ThumbnailStrip.hpp"

#include <optional>


class FocusLayout : public RoomLayout {
private:
  const PageRect        _page;
  const int             _machines;
  const int             _focused;
  const PageSize        _alto;
  const double          _gap;
  const ThumbnailStrip& _strip;

  int thumbnailOf(int machine) const;

public:
  FocusLayout(const PageRect& page, int machines, int focused, const PageSize& alto, double gap);

  PageRect frameOf(int machine) const override;

  std::optional<int> machineAt(const PagePoint& point) const override;

};


#endif
