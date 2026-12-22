#include "doctest.h"

#include "system/AltoBoards.hpp"


TEST_CASE("AltoBoards says which of the two optional boards an Alto has: none, the Trident controller, the Orbit, or both") {
  CHECK_FALSE(AltoBoards::none().hasTrident());
  CHECK_FALSE(AltoBoards::none().hasOrbit());
  CHECK(AltoBoards::withTrident().hasTrident());
  CHECK_FALSE(AltoBoards::withTrident().hasOrbit());
  CHECK_FALSE(AltoBoards::withOrbit().hasTrident());
  CHECK(AltoBoards::withOrbit().hasOrbit());
  CHECK(AltoBoards::withTridentAndOrbit().hasTrident());
  CHECK(AltoBoards::withTridentAndOrbit().hasOrbit());
}
