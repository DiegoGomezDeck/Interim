#include "doctest.h"

#include "session/Speed.hpp"
#include "session/SpeedText.hpp"


TEST_CASE("SpeedText shows the millions of cycles per second with one decimal and the ratio to a real Alto with two") {
  CHECK(SpeedText::of(Speed(7117647, 1000, 60, 600)) == "7.1 Mcycles/s · 1.21× real time");
}

TEST_CASE("SpeedText rounds") {
  CHECK(SpeedText::of(Speed(5870000, 1000, 60, 600)) == "5.9 Mcycles/s · 1.00× real time");
}

TEST_CASE("SpeedText can add the time a frame took to run and draw, with one decimal") {
  CHECK(SpeedText::withFrameTime(Speed(7117647, 1000, 60, 498)) == "7.1 Mcycles/s · 1.21× real time · 8.3 ms/frame");
}

TEST_CASE("SpeedText gives the ratio to real time alone, for where the rest does not fit") {
  CHECK(SpeedText::ratio(Speed(4821600, 1000, 60, 600)) == "0.82×");
  CHECK(SpeedText::ratio(Speed(5880000, 1000, 60, 600)) == "1.00×");
}

TEST_CASE("SpeedText keeps the zero of a hundredth under ten") {
  CHECK(SpeedText::ratio(Speed(294000, 1000, 60, 600)) == "0.05×");
}

TEST_CASE("SpeedText rounds half a tenth up, as the rest of Interim") {
  CHECK(SpeedText::withFrameTime(Speed(7117647, 1000, 4, 1)) == "7.1 Mcycles/s · 1.21× real time · 0.3 ms/frame");
}
