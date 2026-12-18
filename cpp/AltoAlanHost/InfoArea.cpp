#include "InfoArea.hpp"


std::optional<PageRect> InfoArea::in(const PageRect& free, const PageRect& screen) {
  std::optional<PageRect> largest;
  for (const PageRect& room : roomsAround(free, screen)) {
    if (isWorthUsing(room) && (!largest || areaOf(room) > areaOf(*largest))) {
      largest = room;
    }
  }
  if (!largest) {
    return std::nullopt;
  }
  return insideTheMargin(*largest);
}

std::vector<PageRect> InfoArea::roomsAround(const PageRect& free, const PageRect& screen) {
  const PageRect right(screen.maxX(), free.minY(), free.maxX() - screen.maxX(), free.height());
  const PageRect below(free.minX(), screen.maxY(), free.width(), free.maxY() - screen.maxY());
  const PageRect left(free.minX(), free.minY(), screen.minX() - free.minX(), free.height());
  const PageRect above(free.minX(), free.minY(), free.width(), screen.minY() - free.minY());
  return { right, below, left, above };
}

bool InfoArea::isWorthUsing(const PageRect& room) {
  return room.width() >= MIN_WIDTH && room.height() >= MIN_HEIGHT;
}

double InfoArea::areaOf(const PageRect& room) {
  return room.width() * room.height();
}

PageRect InfoArea::insideTheMargin(const PageRect& room) {
  return PageRect(room.minX() + MARGIN, room.minY() + MARGIN, room.width() - 2 * MARGIN, room.height() - 2 * MARGIN);
}
