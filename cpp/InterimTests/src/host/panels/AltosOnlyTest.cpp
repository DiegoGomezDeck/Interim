#include "doctest.h"

#include "panels/AltosOnly.hpp"


TEST_CASE("AltosOnly names the page with nothing but its Altos, for pictures, and says how to leave it, for two seconds") {
  CHECK(AltosOnly::name() == "Altos only");
  CHECK(AltosOnly::detail() == "Nothing else on the page, for a picture");
  CHECK(AltosOnly::howToLeave() == "To leave, hold still on the background for two seconds");
  CHECK(AltosOnly::NOTICE_SECONDS == 2);
}

TEST_CASE("AltosOnly is left by what holds still for two seconds, within 10 points") {
  CHECK(AltosOnly::HOLD_SECONDS == 2);
  CHECK(AltosOnly::isStill(PagePoint(100, 100), PagePoint(106, 107)));
  CHECK_FALSE(AltosOnly::isStill(PagePoint(100, 100), PagePoint(108, 108)));
}
