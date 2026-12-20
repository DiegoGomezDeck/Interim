#ifndef InfoArea_hpp
#define InfoArea_hpp

#include "panels/PageRect.hpp"

#include <optional>
#include <vector>


class InfoArea {
private:
  static constexpr double MARGIN     = 16;
  static constexpr double MIN_WIDTH  = 240;
  static constexpr double MIN_HEIGHT = 120;

  static std::vector<PageRect> roomsAround(const PageRect& free, const PageRect& screen);

  static bool isWorthUsing(const PageRect& room);

  static double areaOf(const PageRect& room);

  static PageRect insideTheMargin(const PageRect& room);

public:
  static std::optional<PageRect> in(const PageRect& free, const PageRect& screen);

};


#endif
