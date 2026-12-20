#include "doctest.h"

#include "progress/EmulationSpeed.hpp"


TEST_CASE("EmulationSpeed tells how many million microcycles the emulator ran per second") {
  CHECK(EmulationSpeed(14000000, 2.0).megacyclesPerSecond() == doctest::Approx(7.0));
}

TEST_CASE("EmulationSpeed compares the emulator with a real Alto, whose microcycle takes 170.068 ns, 5880000 a second (216339G sheet 14)") {
  CHECK(EmulationSpeed(5880000, 1.0).realTimeRatio() == doctest::Approx(1.0));
  CHECK(EmulationSpeed(11760000, 1.0).realTimeRatio() == doctest::Approx(2.0));
}

TEST_CASE("EmulationSpeed reads as Mcycles/s and as times real time") {
  CHECK(EmulationSpeed(14200000, 2.0).text() == "7.1 Mcycles/s · 1.21× real time");
}
