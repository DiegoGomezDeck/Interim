#include "ScreenPlacement.hpp"


static const double SAME_ZOOM = 1e-9;

ScreenPlacement::ScreenPlacement(const std::map<int, TitledScreen>& screens, double zoom) :
  _screens(screens),
  _zoom(zoom)
{
}

ScreenPlacement::ScreenPlacement(int machine, const TitledScreen& screen, double zoom) :
  _screens(),
  _zoom(zoom)
{
  _screens.insert({ machine, screen });
}

double ScreenPlacement::zoom() const {
  return _zoom;
}

const std::map<int, TitledScreen>& ScreenPlacement::screens() const {
  return _screens;
}

const AltoFrames& ScreenPlacement::framesOf(int machine) const {
  return _screens.at(machine).frames();
}

std::vector<int> ScreenPlacement::machines() const {
  std::vector<int> machines;
  for (const auto& [machine, screen] : _screens) {
    machines.push_back(machine);
  }
  return machines;
}

bool ScreenPlacement::shows(int machine) const {
  return _screens.count(machine) > 0;
}

PageRect ScreenPlacement::frameOf(int machine) const {
  return framesOf(machine).screen();
}

PageRect ScreenPlacement::titleOf(int machine) const {
  return _screens.at(machine).title();
}

double ScreenPlacement::topOf(int machine) const {
  return _screens.at(machine).top();
}

bool ScreenPlacement::hasTurnedTitle(int machine) const {
  return _screens.at(machine).hasTurnedTitle();
}

std::optional<int> ScreenPlacement::machineAt(const PagePoint& point) const {
  for (const auto& [machine, screen] : _screens) {
    if (screen.frames().body().contains(point)) {
      return machine;
    }
  }
  return std::nullopt;
}

bool ScreenPlacement::reaches(const PageRect& place) const {
  for (const auto& [machine, screen] : _screens) {
    if (screen.frames().group().meets(place) || screen.title().meets(place)) {
      return true;
    }
  }
  return false;
}

bool ScreenPlacement::isLargerThan(const ScreenPlacement& other) const {
  return _zoom > other._zoom + SAME_ZOOM;
}

bool ScreenPlacement::hasTheScreensOf(const ScreenPlacement& other) const {
  for (const auto& [machine, screen] : _screens) {
    if (!other.shows(machine) || !(other._screens.at(machine) == screen)) {
      return false;
    }
  }
  return _screens.size() == other._screens.size();
}
