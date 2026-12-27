#include "FingerTap.hpp"


std::optional<MouseButton> FingerTap::buttonOf(int fingers) {
  switch (fingers) {
    case 1:
      return MouseButton::RED;
    case 2:
      return MouseButton::BLUE;
    case MOST_FINGERS:
      return MouseButton::YELLOW;
    default:
      return std::nullopt;
  }
}
