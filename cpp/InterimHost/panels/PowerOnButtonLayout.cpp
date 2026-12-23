#include "PowerOnButtonLayout.hpp"

#include <algorithm>


PageRect PowerOnButtonLayout::frameIn(const PageRect& screen) {
  const double width  = std::min(WIDTH, screen.width());
  const double height = std::min(HEIGHT, screen.height());
  return PageRect(screen.midX() - width / 2, screen.midY() - height / 2, width, height);
}
