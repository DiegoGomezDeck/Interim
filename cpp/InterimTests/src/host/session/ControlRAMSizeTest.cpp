#include "doctest.h"

#include "cpu/OneKRAMConfiguration.hpp"
#include "cpu/ThreeKRAMConfiguration.hpp"
#include "session/ControlRAMSize.hpp"

#include <stdexcept>


TEST_CASE("ControlRAMSize names the Alto II's 1K control RAM, the standard one, 1K") {
  CHECK(dynamic_cast<const OneKRAMConfiguration*>(&ControlRAMSize::named("1K")) != nullptr);
}

TEST_CASE("ControlRAMSize names the 3K control RAM option, which Smalltalk-80 needs, 3K") {
  CHECK(dynamic_cast<const ThreeKRAMConfiguration*>(&ControlRAMSize::named("3K")) != nullptr);
}

TEST_CASE("ControlRAMSize refuses a size it does not know, saying the sizes it knows") {
  CHECK_THROWS_WITH_AS(ControlRAMSize::named("2K"), "no control RAM of 2K: it is 1K or 3K", std::invalid_argument);
}
