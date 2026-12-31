#include "doctest.h"

#include "hardwaresound/Fade.hpp"


TEST_CASE("Fade goes from one loudness to the other little by little: two thirds of the way in its time, and nearly all of it in five times that") {
  Fade   fade(0, 0.1, 1000);
  double loudness = 0;
  for (int frame = 0; frame < 100; frame++) {
    loudness = fade.next(true);
  }
  CHECK(loudness == doctest::Approx(0.63).epsilon(0.02));
  for (int frame = 0; frame < 500; frame++) {
    loudness = fade.next(false);
  }
  CHECK(loudness < 0.01);
}
