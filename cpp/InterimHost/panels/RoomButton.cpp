#include "RoomButton.hpp"

#include <cmath>


static const std::string NAME              = "Room button";
static const std::string DETAIL            = "The round one, and the other buttons and signs over the room";
static const std::string HOW_TO_BRING_BACK = "To bring the room button back, hold still on the background for two seconds";

std::string RoomButton::name() {
  return NAME;
}

std::string RoomButton::detail() {
  return DETAIL;
}

std::string RoomButton::howToBringBack() {
  return HOW_TO_BRING_BACK;
}

bool RoomButton::isStill(const PagePoint& start, const PagePoint& now) {
  return std::hypot(now.x() - start.x(), now.y() - start.y()) <= STILL;
}
