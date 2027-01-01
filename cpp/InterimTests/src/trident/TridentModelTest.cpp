#include "doctest.h"

#include "disk/PackGeometry.hpp"
#include "trident/TridentModel.hpp"


static const double MILLISECOND = 1000000;
static const int    CYLINDERS   = 815;

static double milliseconds(const TridentModel& model, int tracks) {
  return (double) model.seekNanoseconds(tracks) / MILLISECOND;
}

static double averageOfRandomSeeks(const TridentModel& model) {
  double sum   = 0;
  double seeks = 0;
  for (int tracks = 1; tracks < CYLINDERS; tracks++) {
    const double pairsOfCylinders = CYLINDERS - tracks;
    sum   += pairsOfCylinders * milliseconds(model, tracks);
    seeks += pairsOfCylinders;
  }
  return sum / seeks;
}

TEST_CASE("TridentModel T-80 seeks in 6 ms to the next track, 28 ms on average of random seeks and 55 ms over its 814 tracks (Century Data 76205-205, May 1979, table 1-1)") {
  CHECK(TridentModel::T80.seekNanoseconds(1) == 6000000);
  CHECK(averageOfRandomSeeks(TridentModel::T80) == doctest::Approx(28).epsilon(0.0005));
  CHECK(milliseconds(TridentModel::T80, 814) == doctest::Approx(55).epsilon(0.0005));
}

TEST_CASE("TridentModel T-300 seeks in 6 ms to the next track, 30 ms on average, '30 milliseconds/random number of seeks', and 55 ms over its 814 tracks (Century Data 76200-402, January 1981)") {
  CHECK(TridentModel::T300.seekNanoseconds(1) == 6000000);
  CHECK(averageOfRandomSeeks(TridentModel::T300) == doctest::Approx(30).epsilon(0.0005));
  CHECK(milliseconds(TridentModel::T300, 814) == doctest::Approx(55).epsilon(0.0005));
}

TEST_CASE("TridentModel takes longer the more tracks it seeks over") {
  for (int tracks = 2; tracks < CYLINDERS; tracks++) {
    CHECK(TridentModel::T80.seekNanoseconds(tracks) > TridentModel::T80.seekNanoseconds(tracks - 1));
    CHECK(TridentModel::T300.seekNanoseconds(tracks) > TridentModel::T300.seekNanoseconds(tracks - 1));
  }
}

TEST_CASE("TridentModel of a pack is the T-300 for one of 19 heads, the T-80 for one of 5") {
  CHECK(TridentModel::of(PackGeometry::T80)  == &TridentModel::T80);
  CHECK(TridentModel::of(PackGeometry::T300) == &TridentModel::T300);
}
