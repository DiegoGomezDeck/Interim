#include "doctest.h"

#include "hytype/DaisyWheel.hpp"

#include <set>


TEST_CASE("DaisyWheel has each of its 96 characters on a petal of its own") {
  std::set<int> petals;
  for (int character = 040; character <= 0177; character++) {
    petals.insert(DaisyWheel::petalOf(character));
  }
  CHECK(petals.size() == 96);
  CHECK(*petals.begin() == 0);
  CHECK(*petals.rbegin() == 95);
}

TEST_CASE("DaisyWheel has its characters where Diablo's standard wheel has them, with the w at the zero position, where every code below 40B turns it (manual 82003, table 5-2)") {
  CHECK(DaisyWheel::petalOf('w') == 0);
  CHECK(DaisyWheel::petalOf(0) == 0);
  CHECK(DaisyWheel::petalOf('D') == 22);
  CHECK(DaisyWheel::petalOf('i') == 85);
  CHECK(DaisyWheel::petalOf('p') == 90);
}

TEST_CASE("DaisyWheel turns to a petal by the shorter way, half a turn at most (manual 82003, 5.9.2)") {
  CHECK(DaisyWheel::petalsBetween(22, 85) == 33);
  CHECK(DaisyWheel::petalsBetween(85, 90) == 5);
  CHECK(DaisyWheel::petalsBetween(90, 85) == 5);
  CHECK(DaisyWheel::petalsBetween(0, 48) == 48);
  CHECK(DaisyWheel::petalsBetween(7, 7) == 0);
}
