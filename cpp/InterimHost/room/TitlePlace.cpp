#include "TitlePlace.hpp"

#include "room/TitleAbove.hpp"
#include "room/TurnedTitle.hpp"


static const TitleAbove  ABOVE;
static const TurnedTitle TURNED;

const TitlePlace& TitlePlace::above() {
  return ABOVE;
}

const TitlePlace& TitlePlace::turned() {
  return TURNED;
}

bool TitlePlace::fitsBeside(const PageRect& screen, const PageRect& page) const {
  const PageRect title = titleOf(screen);
  return title.minX() >= page.minX() && title.minY() >= page.minY();
}
