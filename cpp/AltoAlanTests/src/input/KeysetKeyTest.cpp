#include "doctest.h"

#include "input/KeysetKey.hpp"


TEST_CASE("KeysetKey numbers the five keyset keys from 0, the left-most, to 4, the right-most, as manual 5.3 does") {
  CHECK((int) KeysetKey::KEY_0 == 0);
  CHECK((int) KeysetKey::KEY_4 == 4);
}
