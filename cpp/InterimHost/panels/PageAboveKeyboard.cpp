#include "PageAboveKeyboard.hpp"

#include <algorithm>


PageRect PageAboveKeyboard::of(const PageRect& page, const PageRect& free) {
  if (free.height() >= std::max(SMALLEST_HEIGHT, page.height() * SMALLEST_SHARE_OF_PAGE)) {
    return free;
  }
  return PageRect(free.minX(), page.minY(), free.width(), page.height());
}
