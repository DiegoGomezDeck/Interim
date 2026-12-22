#ifndef ScreenPlacement_hpp
#define ScreenPlacement_hpp

#include "panels/PagePoint.hpp"
#include "panels/PageRect.hpp"
#include "room/TitlePlace.hpp"

#include <map>
#include <optional>


class ScreenPlacement {
private:
  std::map<int, PageRect> _frames;
  const TitlePlace*       _titles;
  double                  _zoom;

public:
  ScreenPlacement(const std::map<int, PageRect>& frames, const TitlePlace& titles, double zoom);

  double zoom() const;

  bool shows(int machine) const;

  PageRect frameOf(int machine) const;

  PageRect titleOf(int machine) const;

  bool hasTurnedTitles() const;

  std::optional<int> machineAt(const PagePoint& point) const;

  bool isLargerThan(const ScreenPlacement& other) const;

  bool operator==(const ScreenPlacement& other) const;

};


#endif
