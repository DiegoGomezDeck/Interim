#include "TitlePlace.hpp"

#include <algorithm>


double TitlePlace::lengthOn(const PageRect& screen) {
  return std::min(screen.width(), screen.height());
}

bool TitlePlace::fitsBeside(const PageRect& screen, const PageRect& page) const {
  const PageRect title = titleOf(screen);
  return title.minX() >= page.minX() && title.minY() >= page.minY();
}
