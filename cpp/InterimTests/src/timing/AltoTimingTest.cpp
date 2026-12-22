#include "doctest.h"

#include "timing/AltoTiming.hpp"


TEST_CASE("AltoTiming counts the whole microcycles of 170 ns in a time: none in 169 ns, 1 in 170 ns and in 339 ns, 2 in 340 ns") {
  CHECK(AltoTiming::cyclesIn(169) == 0);
  CHECK(AltoTiming::cyclesIn(170) == 1);
  CHECK(AltoTiming::cyclesIn(339) == 1);
  CHECK(AltoTiming::cyclesIn(340) == 2);
}

TEST_CASE("AltoTiming::FIELD_CYCLES is the 98000 microcycles of a field of 16.66 ms, 875 half scanlines of 112 microcycles") {
  const long long fieldCycles = AltoTiming::FIELD_CYCLES;
  CHECK(fieldCycles == 98000);
  CHECK(AltoTiming::cyclesIn(16660000) == fieldCycles);
}

TEST_CASE("AltoTiming runs 5880000 microcycles a second, 170.068 ns each, as the 74S163 a61 divides the 29.4 MHz of the K1100A oscillator a51 by 5 (216339G sheet 14), where ContrAlto 2's microcycle of 170 ns makes 5882352.9") {
  const long long cyclesPerSecond = AltoTiming::CYCLES_PER_SECOND;
  CHECK(cyclesPerSecond == 5880000);
}

TEST_CASE("AltoTiming gives the time of the Scheduler's clock, which counts 170 a microcycle, for a time in nanoseconds of a device with a clock of its own: 2499 of 2500, as a microcycle lasts 170.068 ns (216339G sheet 14), so the 3333333 ns of a Diablo 31's sector are 3331999 on the Scheduler's clock, 19600 microcycles, where ContrAlto 2 counts 19607.8") {
  CHECK(AltoTiming::schedulerNanoseconds(2500) == 2499);
  CHECK(AltoTiming::schedulerNanoseconds(3333333) == 3331999);
  CHECK(AltoTiming::cyclesIn(AltoTiming::schedulerNanoseconds(3333333) + AltoTiming::NOMINAL_CYCLE_NANOSECONDS - 1) == 19600);
}

TEST_CASE("AltoTiming names the nanoseconds of a millisecond and of a second") {
  const long long milli  = AltoTiming::NANOSECONDS_PER_MILLI;
  const long long second = AltoTiming::NANOSECONDS_PER_SECOND;
  CHECK(milli  == 1000000);
  CHECK(second == 1000000000);
}
