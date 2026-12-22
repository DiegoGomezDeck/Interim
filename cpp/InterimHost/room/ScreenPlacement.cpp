#include "ScreenPlacement.hpp"

static const double SAME_ZOOM = 1e-9;

ScreenPlacement::ScreenPlacement(const std::map<int, PageRect>& frames, const TitlePlace& titles, double zoom) :
  _frames(frames),
  _titles(&titles),
  _zoom(zoom)
{
}

double ScreenPlacement::zoom() const {
  return _zoom;
}

bool ScreenPlacement::shows(int machine) const {
  return _frames.count(machine) > 0;
}

PageRect ScreenPlacement::frameOf(int machine) const {
  return _frames.at(machine);
}

PageRect ScreenPlacement::titleOf(int machine) const {
  return _titles->titleOf(frameOf(machine));
}

bool ScreenPlacement::hasTurnedTitles() const {
  return _titles->isTurned();
}

std::optional<int> ScreenPlacement::machineAt(const PagePoint& point) const {
  for (const auto& [machine, frame] : _frames) {
    if (frame.contains(point)) {
      return machine;
    }
  }
  return std::nullopt;
}

bool ScreenPlacement::isLargerThan(const ScreenPlacement& other) const {
  return _zoom > other._zoom + SAME_ZOOM;
}

bool ScreenPlacement::operator==(const ScreenPlacement& other) const {
  return _titles == other._titles && _frames == other._frames;
}
