#ifndef ScreenPlacement_hpp
#define ScreenPlacement_hpp

#include "panels/PagePoint.hpp"
#include "panels/PageRect.hpp"
#include "room/TitledScreen.hpp"

#include <map>
#include <optional>
#include <vector>


class ScreenPlacement {
private:
  std::map<int, TitledScreen> _screens;
  double                      _zoom;

public:
  ScreenPlacement(const std::map<int, TitledScreen>& screens, double zoom);

  ScreenPlacement(int machine, const TitledScreen& screen, double zoom);

  double zoom() const;

  const std::map<int, TitledScreen>& screens() const;

  std::vector<int> machines() const;

  bool shows(int machine) const;

  const AltoFrames& framesOf(int machine) const;

  PageRect frameOf(int machine) const;

  PageRect titleOf(int machine) const;

  double topOf(int machine) const;

  bool hasTurnedTitle(int machine) const;

  std::optional<int> machineAt(const PagePoint& point) const;

  bool reaches(const PageRect& place) const;

  bool isLargerThan(const ScreenPlacement& other) const;

  bool hasTheScreensOf(const ScreenPlacement& other) const;

};


#endif
