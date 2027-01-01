#include "doctest.h"

#include "SetupSetting.hpp"

#include <stdexcept>


TEST_CASE("SetupSetting is found by its name, and its words have the order of their swatches") {
  const SetupSetting border = SetupSetting::named(SetupSetting::BORDER);
  CHECK(border.name() == SetupSetting::BORDER);
  CHECK(border.indexOf("none") == 0);
  CHECK(border.indexOf("white") == 2);
  CHECK(border.indexOf("green") == -1);
  CHECK_THROWS_AS(SetupSetting::named("smell"), std::invalid_argument);
}
