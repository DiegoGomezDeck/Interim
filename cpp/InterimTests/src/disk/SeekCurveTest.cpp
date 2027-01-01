#include "doctest.h"

#include "disk/SeekCurve.hpp"


TEST_CASE("SeekCurve adds to the time a drive takes to settle one that grows with the square root of the tracks, while the arm speeds up and brakes, and one that grows with the tracks, while it coasts") {
  const SeekCurve curve(8000000, 3000000, 20000);
  CHECK(curve.nanoseconds(1)   == 8000000 + 3000000 + 20000);
  CHECK(curve.nanoseconds(4)   == 8000000 + 2 * 3000000 + 4 * 20000);
  CHECK(curve.nanoseconds(100) == 8000000 + 10 * 3000000 + 100 * 20000);
}
