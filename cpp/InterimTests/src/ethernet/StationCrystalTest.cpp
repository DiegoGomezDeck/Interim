#include "doctest.h"

#include "ethernet/StationCrystal.hpp"

#include <set>


static const int MILLION = 1000000;

static int gainedInAMillionCycles(int station) {
  const StationCrystal crystal(station);
  int                  gained = 0;
  for (long long cycles = 0; cycles < MILLION; cycles++) {
    if (crystal.cyclesToNextGain(cycles) == 0) {
      gained++;
    }
  }
  return gained;
}

TEST_CASE("StationCrystal gives each station of a cable a pace of its own, the first one's the nominal and none more than 200 cycles in a million ahead of it, the 0.01 % either way of a crystal oscillator") {
  const int     stations = 20;
  std::set<int> paces;
  CHECK(gainedInAMillionCycles(0) == 0);
  for (int station = 0; station < stations; station++) {
    const int gained = gainedInAMillionCycles(station);
    CHECK(gained <= 200);
    paces.insert(gained);
  }
  CHECK(paces.size() == (size_t) stations);
}

TEST_CASE("StationCrystal tells from the cycles an Alto has run how many it runs before the next one it gains, so that an Alto opened from a snapshot gains it at the same cycle") {
  const StationCrystal crystal(1);
  const int            next = crystal.cyclesToNextGain(0);
  CHECK(crystal.cyclesToNextGain(1) == next - 1);
  CHECK(crystal.cyclesToNextGain(next) == 0);
  CHECK(crystal.cyclesToNextGain(next + 1) == next);
}
