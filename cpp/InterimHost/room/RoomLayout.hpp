#ifndef RoomLayout_hpp
#define RoomLayout_hpp

#include "panels/PagePoint.hpp"
#include "panels/PageRect.hpp"

#include <optional>


class RoomLayout {
public:
  virtual ~RoomLayout() {
  }

  virtual PageRect frameOf(int machine) const = 0;

  virtual PageRect captionOf(int machine) const = 0;

  virtual std::optional<int> machineAt(const PagePoint& point) const = 0;

};


#endif
