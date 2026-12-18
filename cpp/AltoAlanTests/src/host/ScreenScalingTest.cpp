#include "doctest.h"

#include "AntialiasedScaling.hpp"
#include "PixelPerfectScaling.hpp"


static const double ALTO_WIDTH       = 606;
static const double ALTO_HEIGHT      = 808;
static const double PIXELS_PER_POINT = 2;

TEST_CASE("PixelPerfectScaling takes the most whole pixels for each Alto point that fit") {
  const PixelPerfectScaling scaling;
  CHECK(scaling.pointsPerAltoPoint(834 / ALTO_WIDTH, PIXELS_PER_POINT) == doctest::Approx(1));
  CHECK(scaling.pointsPerAltoPoint(1032 / ALTO_WIDTH, PIXELS_PER_POINT) == doctest::Approx(1.5));
}

TEST_CASE("PixelPerfectScaling takes one pixel when less than one fits") {
  const PixelPerfectScaling scaling;
  CHECK(scaling.pointsPerAltoPoint(400 / ALTO_HEIGHT, PIXELS_PER_POINT) == doctest::Approx(0.5));
}

TEST_CASE("PixelPerfectScaling needs no smoothing") {
  const PixelPerfectScaling scaling;
  CHECK_FALSE(scaling.isSmooth());
}

TEST_CASE("AntialiasedScaling fills the room there is smoothly") {
  const AntialiasedScaling scaling;
  const double             fitting = 834 / ALTO_WIDTH;
  CHECK(scaling.pointsPerAltoPoint(fitting, PIXELS_PER_POINT) == doctest::Approx(fitting));
  CHECK(scaling.isSmooth());
}
