#include "PageOverHomeIndicator.hpp"


PageRect PageOverHomeIndicator::of(const PageRect& bounds, const PageRect& safe, const PageRect& free) {
  const bool reachesTheBottom = free.maxY() == safe.maxY();
  if (!reachesTheBottom) {
    return free;
  }
  return PageRect(free.minX(), free.minY(), free.width(), bounds.maxY() - free.minY());
}
