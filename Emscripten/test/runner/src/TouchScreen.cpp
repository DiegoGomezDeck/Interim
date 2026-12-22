#include "TouchScreen.hpp"


TouchScreen::TouchScreen(const Page& page) :
  _page(page)
{
}

JSON TouchScreen::touchPoints(const std::vector<Finger>& fingers) {
  JSON points = JSON::array({});
  for (const Finger& finger : fingers) {
    points.add(JSON::object({ { "x", finger.x }, { "y", finger.y }, { "id", finger.id } }));
  }
  return points;
}

TouchScreen::Finger TouchScreen::middleOf(const JSON& box, int id) {
  return { box["x"].asNumber() + box["width"].asNumber() / 2, box["y"].asNumber() + box["height"].asNumber() / 2, id };
}

void TouchScreen::start(const std::vector<Finger>& fingers) const {
  _page.dispatchTouch("touchStart", touchPoints(fingers));
}

void TouchScreen::move(const std::vector<Finger>& fingers) const {
  _page.dispatchTouch("touchMove", touchPoints(fingers));
}

void TouchScreen::end() const {
  _page.dispatchTouch("touchEnd", touchPoints({}));
}

void TouchScreen::tap(const Finger& finger) const {
  start({ finger });
  end();
}

void TouchScreen::drag(const Finger& from, int stepPixels, int steps) const {
  start({ from });
  for (int moved = 1; moved <= steps; moved++) {
    move({ { from.x + moved * stepPixels, from.y + moved * stepPixels, from.id } });
  }
  end();
}
