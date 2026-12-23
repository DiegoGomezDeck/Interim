#include "doctest.h"

#include "screen/EightPointsRGBA.hpp"


static const unsigned char OPAQUE = 255;
static const unsigned char BLACK  = 0;
static const unsigned char WHITE  = 255;

static void checkPoint(const EightPointsRGBA& points, int bits, int x, unsigned char shade) {
  const unsigned char* const point = points.of(bits) + x * EightPointsRGBA::RGBA_BYTES;
  CHECK(point[0] == shade);
  CHECK(point[1] == shade);
  CHECK(point[2] == shade);
  CHECK(point[3] == OPAQUE);
}

TEST_CASE("EightPointsRGBA holds eight white points, opaque, for a byte of zeros") {
  const EightPointsRGBA points;
  for (int x = 0; x < EightPointsRGBA::POINTS; x++) {
    checkPoint(points, 0, x, WHITE);
  }
}

TEST_CASE("EightPointsRGBA holds a 1 bit black, the leftmost bit (200B) at x 0") {
  const int             leftmostAndRightmost = 0201;
  const EightPointsRGBA points;
  checkPoint(points, leftmostAndRightmost, 0, BLACK);
  checkPoint(points, leftmostAndRightmost, 1, WHITE);
  checkPoint(points, leftmostAndRightmost, 6, WHITE);
  checkPoint(points, leftmostAndRightmost, 7, BLACK);
}

TEST_CASE("EightPointsRGBA holds eight black points for a byte of ones") {
  const int             ones = 0377;
  const EightPointsRGBA points;
  for (int x = 0; x < EightPointsRGBA::POINTS; x++) {
    checkPoint(points, ones, x, BLACK);
  }
}
