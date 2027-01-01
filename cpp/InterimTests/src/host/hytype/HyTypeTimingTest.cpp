#include "doctest.h"

#include "hytype/HyTypeTiming.hpp"
#include "snapshot/Snapshot.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "timing/AltoTiming.hpp"

#include <memory>
#include <string>
#include <vector>


static const int       COLUMN = 6;
static const long long START  = 1000000;

static long long afterMillis(double millis) {
  return START + AltoTiming::cyclesIn((long long) (millis * AltoTiming::NANOSECONDS_PER_MILLI));
}

static double millisBetween(long long first, long long second) {
  return (double) (second - first) * AltoTiming::NOMINAL_CYCLE_NANOSECONDS / AltoTiming::NANOSECONDS_PER_MILLI;
}

static long long wheelReadyFrom(const HyTypeTiming& timing, long long cycle) {
  long long ready = cycle;
  while (!timing.isWheelReady(ready)) {
    ready++;
  }
  return ready;
}

static long long carriageReadyFrom(const HyTypeTiming& timing, long long cycle) {
  long long ready = cycle;
  while (!timing.isCarriageReady(ready)) {
    ready++;
  }
  return ready;
}

static std::vector<long long> strikesOf(const std::string& text, int strikesPerLetter) {
  HyTypeTiming           timing;
  std::vector<long long> strikes;
  long long              cycle = START;
  for (const char letter : text) {
    for (int strike = 0; letter != ' ' && strike < strikesPerLetter; strike++) {
      cycle = wheelReadyFrom(timing, cycle);
      timing.strike(cycle, letter);
      strikes.push_back(timing.lastStrike());
    }
    cycle = carriageReadyFrom(timing, cycle);
    timing.moveCarriage(cycle, COLUMN);
  }
  return strikes;
}

TEST_CASE("HyTypeTiming is ready for everything until it is given work") {
  const HyTypeTiming timing;
  CHECK(timing.isWheelReady(0));
  CHECK(timing.isCarriageReady(0));
  CHECK(timing.isPaperReady(0));
}

TEST_CASE("HyTypeTiming feeds the paper a step each 5 ms, and lets it settle for 45 ms (manual 82003, 5.6.2)") {
  for (const int displacement : { 8, -8 }) {
    HyTypeTiming timing;
    timing.feedPaper(START, displacement);
    CHECK_FALSE(timing.isPaperReady(afterMillis(84.9)));
    CHECK(timing.isPaperReady(afterMillis(85.1)));
    CHECK(timing.isCarriageReady(START));
    CHECK(timing.isWheelReady(START));
  }
}

TEST_CASE("HyTypeTiming takes the carriage across the 13.2 inches of its line in 400 ms (manual 82003, table 1-1), and a column in 15 ms") {
  HyTypeTiming line;
  HyTypeTiming column;
  line.moveCarriage(START, 792);
  column.moveCarriage(START, -COLUMN);
  CHECK_FALSE(line.isCarriageReady(afterMillis(398)));
  CHECK(line.isCarriageReady(afterMillis(400)));
  CHECK_FALSE(column.isCarriageReady(afterMillis(14.5)));
  CHECK(column.isCarriageReady(afterMillis(15)));
}

TEST_CASE("HyTypeTiming has nothing to move for a carriage movement of 0, and only settles for 2 ms (manual 82003, 5.7.2)") {
  HyTypeTiming timing;
  timing.moveCarriage(START, 0);
  CHECK_FALSE(timing.isCarriageReady(afterMillis(1.9)));
  CHECK(timing.isCarriageReady(afterMillis(2.1)));
}

TEST_CASE("HyTypeTiming strikes once the wheel has turned and settled, and later the farther the letter is on the wheel") {
  HyTypeTiming near;
  HyTypeTiming far;
  near.strike(START, 'z');
  far.strike(START, '=');
  CHECK(near.lastStrike() > afterMillis(4));
  CHECK(far.lastStrike() > near.lastStrike());
}

TEST_CASE("HyTypeTiming has the wheel ready 4.2 ms after it strikes, the 2.3 of the hammer and the 1.9 of its release (manual 82003, 5.9.2)") {
  HyTypeTiming timing;
  timing.strike(START, 'a');
  CHECK(millisBetween(timing.lastStrike(), wheelReadyFrom(timing, START)) == doctest::Approx(4.2).epsilon(0.001));
}

TEST_CASE("HyTypeTiming keeps the hammer back while the carriage or the paper moves (manual 82003, 5.9.2)") {
  HyTypeTiming carriage;
  HyTypeTiming paper;
  carriage.moveCarriage(START, 792);
  carriage.strike(START, 'a');
  paper.feedPaper(START, 100);
  paper.strike(START, 'a');
  CHECK(carriage.isCarriageReady(carriage.lastStrike()));
  CHECK_FALSE(carriage.isCarriageReady(carriage.lastStrike() - 1));
  CHECK(paper.isPaperReady(paper.lastStrike()));
  CHECK_FALSE(paper.isPaperReady(paper.lastStrike() - 1));
}

TEST_CASE("HyTypeTiming keeps the carriage and the paper back until 1 ms after the hammer, 3.3 ms after it strikes (manual 82003, 5.9.2)") {
  HyTypeTiming timing;
  timing.strike(START, 'a');
  timing.moveCarriage(START, 0);
  timing.feedPaper(START, 1);
  CHECK(millisBetween(timing.lastStrike(), carriageReadyFrom(timing, START)) == doctest::Approx(3.3 + 2).epsilon(0.001));
  CHECK_FALSE(timing.isPaperReady(timing.lastStrike() + AltoTiming::cyclesIn(53 * AltoTiming::NANOSECONDS_PER_MILLI)));
  CHECK(timing.isPaperReady(timing.lastStrike() + AltoTiming::cyclesIn(54 * AltoTiming::NANOSECONDS_PER_MILLI)));
}

TEST_CASE("HyTypeTiming strikes the same letter every 16 ms, the time its ribbon takes to advance, as the HyType of PARC does with bold in the film of Gypsy of 1975 (manual 82003, figure 5-34G)") {
  const std::vector<long long> strikes = strikesOf("a", 8);
  for (size_t strike = 1; strike < strikes.size(); strike++) {
    CHECK(millisBetween(strikes[strike - 1], strikes[strike]) == doctest::Approx(16).epsilon(0.001));
  }
}

TEST_CASE("HyTypeTiming types a title in bold as the film of Gypsy of 1975: a letter each 141 ms, and about 14 more for a space") {
  const std::vector<long long> strikes = strikesOf("COMPUTER AIDED", 8);
  CHECK(millisBetween(strikes[0], strikes[7 * 8]) / 7 == doctest::Approx(141).epsilon(0.01));
  CHECK(millisBetween(strikes[7 * 8], strikes[8 * 8]) == doctest::Approx(141 + 14).epsilon(0.015));
}

TEST_CASE("HyTypeTiming is busy for 4 seconds when it is restored (manual 82003, 4.4.2), and leaves the wheel at the w") {
  HyTypeTiming timing;
  HyTypeTiming rested;
  timing.strike(START, '=');
  timing.restore(START);
  CHECK_FALSE(timing.isWheelReady(afterMillis(3999)));
  CHECK_FALSE(timing.isCarriageReady(afterMillis(3999)));
  CHECK_FALSE(timing.isPaperReady(afterMillis(3999)));
  CHECK(timing.isWheelReady(afterMillis(4001)));
  CHECK(timing.isCarriageReady(afterMillis(4001)));
  CHECK(timing.isPaperReady(afterMillis(4001)));
  timing.strike(afterMillis(4001), 'z');
  rested.strike(afterMillis(4001), 'z');
  CHECK(timing.lastStrike() == rested.lastStrike());
}

TEST_CASE("HyTypeTiming at rest is ready at any cycle, whatever it was doing") {
  HyTypeTiming timing;
  timing.restore(START);
  timing.rest();
  CHECK(timing.isWheelReady(0));
  CHECK(timing.isCarriageReady(0));
  CHECK(timing.isPaperReady(0));
}

TEST_CASE("HyTypeTiming restored from a snapshot is ready when the one saved would have been, and strikes when it would") {
  const std::unique_ptr<Snapshot> snapshot = std::make_unique<Snapshot>();
  SnapshotWriter                  writer(snapshot.get());
  HyTypeTiming                    saved;
  HyTypeTiming                    restored;
  saved.strike(START, '=');
  saved.moveCarriage(START, COLUMN);
  saved.feedPaper(START, 8);
  saved.saveTo(&writer);
  SnapshotReader reader(snapshot.get());
  restored.restoreFrom(&reader);
  CHECK(wheelReadyFrom(restored, START) == wheelReadyFrom(saved, START));
  CHECK(carriageReadyFrom(restored, START) == carriageReadyFrom(saved, START));
  for (HyTypeTiming* timing : { &saved, &restored }) {
    timing->strike(START, '>');
  }
  CHECK(restored.lastStrike() == saved.lastStrike());
}
