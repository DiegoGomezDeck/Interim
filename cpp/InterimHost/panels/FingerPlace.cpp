#include "FingerPlace.hpp"

#include <algorithm>


PageRect FingerPlace::around(const PageRect& rect) {
  const double width  = std::max(FINGER, rect.width());
  const double height = std::max(FINGER, rect.height());
  return PageRect(rect.midX() - width / 2, rect.midY() - height / 2, width, height);
}
