#include "doctest.h"

#include "progress/EmulationSpeed.hpp"


TEST_CASE("EmulationSpeed tells how many million microcycles the emulator ran per second") {
  CHECK(EmulationSpeed(14000000, 2.0).megacyclesPerSecond() == doctest::Approx(7.0));
}

TEST_CASE("EmulationSpeed compares the emulator with a real Alto, whose microcycle takes 170 ns") {
  CHECK(EmulationSpeed(1000000, 0.17).realTimeRatio() == doctest::Approx(1.0));
  CHECK(EmulationSpeed(2000000, 0.17).realTimeRatio() == doctest::Approx(2.0));
}

TEST_CASE("EmulationSpeed reads as Mcycles/s and as times real time") {
  CHECK(EmulationSpeed(14200000, 2.0).text() == "7.1 Mcycles/s · 1.21× real time");
}
