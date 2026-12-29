#include "AltosOnly.hpp"

#include <cmath>


static const std::string NAME         = "Altos only";
static const std::string DETAIL       = "Nothing else on the page, for a picture";
static const std::string HOW_TO_LEAVE = "To leave, hold still on the background for two seconds";

std::string AltosOnly::name() {
  return NAME;
}

std::string AltosOnly::detail() {
  return DETAIL;
}

std::string AltosOnly::howToLeave() {
  return HOW_TO_LEAVE;
}

bool AltosOnly::isStill(const PagePoint& start, const PagePoint& now) {
  return std::hypot(now.x() - start.x(), now.y() - start.y()) <= STILL;
}
