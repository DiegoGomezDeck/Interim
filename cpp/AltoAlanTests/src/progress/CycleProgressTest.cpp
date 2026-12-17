#include "doctest.h"

#include "fakes/OutputStreamSpy.hpp"
#include "progress/CycleProgress.hpp"


static const int MILLION = 1000000;

static void cycle(CycleProgress& progress, int cycles) {
  for (int cycle = 0; cycle < cycles; cycle++) {
    progress.cycled();
  }
}

TEST_CASE("CycleProgress tells, every so many million microcycles, how many of the run's microcycles are done") {
  OutputStreamSpy out;
  CycleProgress   progress(out, 3 * MILLION, MILLION);
  cycle(progress, MILLION - 1);
  CHECK(out.str() == "");
  cycle(progress, 2 * MILLION + 1);
  CHECK(out.str() == "  1M/3M cycles\n  2M/3M cycles\n  3M/3M cycles\n");
}

TEST_CASE("CycleProgress flushes each report, so it shows through a pipe while the run goes on") {
  OutputStreamSpy out;
  CycleProgress   progress(out, 2 * MILLION, MILLION);
  cycle(progress, MILLION);
  CHECK(out.flushes() == 1);
}
