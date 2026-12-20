#include "doctest.h"

#include "session/DeviceRandomSource.hpp"

#include <set>


TEST_CASE("DeviceRandomSource draws below the bound and from zero, so every address from 1 to 375B can be proposed") {
  DeviceRandomSource random;
  std::set<int>      drawn;
  for (int draw = 0; draw < 1000; draw++) {
    drawn.insert(random.below(4));
  }
  CHECK(drawn == std::set<int>({0, 1, 2, 3}));
}

TEST_CASE("DeviceRandomSource draws zero when the bound is one") {
  DeviceRandomSource random;
  CHECK(random.below(1) == 0);
}
