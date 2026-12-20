#include "doctest.h"

#include "session/BlankTridentGeometry.hpp"
#include "trident/TridentGeometry.hpp"

#include <stdexcept>


TEST_CASE("BlankTridentGeometry gives the geometry of a blank Trident pack by the name a run gives it") {
  CHECK(BlankTridentGeometry::named("blank T-80").heads()  == TridentGeometry::T80.heads());
  CHECK(BlankTridentGeometry::named("blank T-300").heads() == TridentGeometry::T300.heads());
  CHECK_THROWS_AS(BlankTridentGeometry::named("blank T-200"), std::invalid_argument);
}
