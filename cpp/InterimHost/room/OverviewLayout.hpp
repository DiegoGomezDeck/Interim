#ifndef OverviewLayout_hpp
#define OverviewLayout_hpp

#include "panels/PagePoint.hpp"
#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"
#include "room/RoomLayout.hpp"
#include "room/ScreenGrid.hpp"

#include <optional>


class OverviewLayout : public RoomLayout {
private:
  const ScreenGrid _grid;

public:
  OverviewLayout(const PageRect& page, int machines, const PageSize& alto, double gap, double caption);

  PageRect frameOf(int machine) const override;

  PageRect captionOf(int machine) const override;

  std::optional<int> machineAt(const PagePoint& point) const override;

};


#endif
