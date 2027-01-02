#include "doctest.h"

#include "acceptance/SieveRun.hpp"
#include "demos/CommittedMicrocode.hpp"
#include "files/PROMImageFiles.hpp"
#include "microassembler/AssembledPROMs.hpp"
#include "microassembler/MicroAssembler.hpp"
#include "timing/AltoTiming.hpp"

#include <cstdlib>
#include <string>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const int       PRIMES_BELOW_A_MILLION = 78498;
static const long long LEAST_NANOSECONDS      = 5 * AltoTiming::NANOSECONDS_PER_SECOND;
static const long long ONE_MILLISECOND_CYCLES = AltoTiming::CYCLES_PER_SECOND / 1000;

TEST_CASE("The sieve microcode of Interim finds the primes below 1,000,000 on an Alto II with no disk, shows its sieve while it works, and stops after 5 seconds of whole passes") {
  const std::vector<unsigned short> reference = SieveRun::referenceSieve();
  const PROMImageFiles              proms(CommittedMicrocode::romFolder("sieve"));
  SieveRun                          run(&proms);
  CHECK(SieveRun::primesIn(reference) == PRIMES_BELOW_A_MILLION);

  run.runUntilPassCount(1);
  const long long firstPassCycles = run.alto()->cycles();
  MESSAGE("the first pass takes " << firstPassCycles << " cycles");
  CHECK(!run.isFinished());
  CHECK(run.sieve() == reference);

  int framesWithOtherWords = 0;
  while (!run.isFinished()) {
    framesWithOtherWords += run.drawsWhatTheSieveHoldsInAFrame() ? 0 : 1;
  }
  CHECK(framesWithOtherWords == 0);

  CHECK(run.sieve() == reference);
  CHECK(SieveRun::primesIn(run.sieve()) == PRIMES_BELOW_A_MILLION);
  CHECK(run.ticks() * AltoTiming::SCANLINE_NANOSECONDS >= LEAST_NANOSECONDS);
  CHECK(std::abs(run.ticks() * AltoTiming::MRT_WAKEUP_CYCLES - run.finishedCycle()) < ONE_MILLISECOND_CYCLES);
  CHECK(run.passCount() == (run.finishedCycle() + firstPassCycles / 2) / firstPassCycles);
  MESSAGE("it finishes after " << run.passCount() << " passes, " << run.ticks() << " ticks and " << run.finishedCycle() << " cycles");

  run.alto()->run(2 * AltoTiming::FIELD_CYCLES);
  CHECK(run.screen() == std::vector<unsigned short>(reference.begin(), reference.begin() + SieveRun::SCREEN_WORDS));
  CHECK(!run.alto()->isHalted());
}

static void replace(std::string* text, const std::string& some, const std::string& other) {
  REQUIRE(text->find(some) != std::string::npos);
  text->replace(text->find(some), some.size(), other);
}

TEST_CASE("The sieve microcode stops after one pass when a pass takes long enough, also when the low word of the ticks is less than that of the least time") {
  std::string source = CommittedMicrocode::source("sieve");
  replace(&source, "ENOUGH.HIGH     2", "ENOUGH.HIGH     0");
  replace(&source, "ENOUGH.LOW      231", "ENOUGH.LOW      50000");
  const AssembledPROMs proms(MicroAssembler::assemble(source));
  SieveRun             run(&proms);
  run.runUntilPassCount(1);
  CHECK(run.alto()->cycles() / AltoTiming::MRT_WAKEUP_CYCLES % 65536 < 50000);
  run.drawsWhatTheSieveHoldsInAFrame();
  CHECK(run.isFinished());
  CHECK(run.passCount() == 1);
}

TEST_SUITE_END();
