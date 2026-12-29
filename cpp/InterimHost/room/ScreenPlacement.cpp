#include "ScreenPlacement.hpp"

#include <algorithm>


static const double SAME_ZOOM = 1e-9;

ScreenPlacement::ScreenPlacement(const std::map<int, TitledScreen>& screens, double zoom) :
  _screens(screens),
  _zoom(zoom)
{
}

double ScreenPlacement::zoom() const {
  return _zoom;
}

bool ScreenPlacement::shows(int machine) const {
  return _screens.count(machine) > 0;
}

PageRect ScreenPlacement::frameOf(int machine) const {
  return _screens.at(machine).frame();
}

PageRect ScreenPlacement::titleOf(int machine) const {
  return _screens.at(machine).title();
}

bool ScreenPlacement::hasTurnedTitle(int machine) const {
  return _screens.at(machine).hasTurnedTitle();
}

std::optional<int> ScreenPlacement::machineAt(const PagePoint& point) const {
  for (const auto& [machine, screen] : _screens) {
    if (screen.frame().contains(point)) {
      return machine;
    }
  }
  return std::nullopt;
}

bool ScreenPlacement::reaches(const PageRect& place) const {
  return std::any_of(_screens.begin(), _screens.end(), [&place](const auto& shown) {
    return shown.second.frame().meets(place) || shown.second.title().meets(place);
  });
}

bool ScreenPlacement::isLargerThan(const ScreenPlacement& other) const {
  return _zoom > other._zoom + SAME_ZOOM;
}

bool ScreenPlacement::operator==(const ScreenPlacement& other) const {
  return _screens == other._screens;
}
