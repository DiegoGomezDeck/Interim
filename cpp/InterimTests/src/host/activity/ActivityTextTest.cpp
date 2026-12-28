#include "doctest.h"

#include "activity/ActivityText.hpp"


TEST_CASE("ActivityText says that an Alto is off, and that the lamps are an aid of the emulator") {
  CHECK(ActivityText::off() == "The Alto is off.");
  CHECK(ActivityText::note() == "In each frame. An emulator aid: a real Alto has no such lamps.");
}
